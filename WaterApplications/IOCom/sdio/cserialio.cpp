#include "cserialio.h"

#include "../include/settingsadapter.h"
#include "../include/SDIO/io_settings.h"
#include "../include/log/log.h"

#include <QSerialPortInfo>
#include <fstream>
#include <thread>

#include <QDebug>

static constexpr std::chrono::milliseconds kWriteTimeout = std::chrono::milliseconds{30};
static constexpr std::chrono::milliseconds kcomnTimeout = std::chrono::milliseconds{3000};
// The card stops Type 2 if it gets no LIVE for 3 s
static constexpr std::chrono::milliseconds kheartbeat = std::chrono::milliseconds{1000};

CSerialInterface::CSerialInterface()
{
    m_write_timeout=std::make_shared<QTimer>(this);
    m_comn_timeout_=std::make_shared<QTimer>(this);
    m_heartbeat_=std::make_shared<QTimer>(this);

    try{
        settingsAdapter::read_bool(log_communication_, CFG_IO_LOG_COMMUNICATION);
        settingsAdapter::read_bool(log_heart_beat_, CFG_IO_LOG_HEARTBEAT);
    }catch (const std::exception&) {}

    std::ofstream portinfofile;
    portinfofile.open ("port.info");
    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos) {
        port_list_.push_back(portInfo.portName().toStdString());
        portinfofile << "\n"
                     << "Port:" << portInfo.portName().toStdString() << "\n"
                     << "Location:" << portInfo.systemLocation().toStdString() << "\n"
                     << "Description:" << portInfo.description().toStdString() << "\n"
                     << "Manufacturer:" << portInfo.manufacturer().toStdString() << "\n"
                     << "Serial number:" << portInfo.serialNumber().toStdString() << "\n"
                     << "Vendor Identifier:" << (portInfo.hasVendorIdentifier() ? std::to_string(portInfo.vendorIdentifier()) : "") << "\n"
                     << "Product Identifier:" << (portInfo.hasProductIdentifier() ? std::to_string(portInfo.productIdentifier()) : "");
    }
    portinfofile.close();
}

void CSerialInterface::open_port()
{
    if(serial_port_handle_){
        if(serial_port_handle_->isOpen()){
            serial_port_handle_->close();
        }
        serial_port_handle_.reset();
    }
    serial_port_handle_ = std::make_shared<QSerialPort>();
    serial_port_handle_->setPortName(QString::fromStdString(port_name_));
    serial_port_handle_->setBaudRate(QSerialPort::Baud19200);
    serial_port_handle_->setDataBits(QSerialPort::Data8);
    serial_port_handle_->setParity(QSerialPort::NoParity);
    serial_port_handle_->setStopBits(QSerialPort::OneStop);
    serial_port_handle_->setFlowControl(QSerialPort::NoFlowControl);
    if (!serial_port_handle_->open(QIODevice::ReadWrite)) {
        std::string comm_open_error = std::string("Failed to open serial port ") + port_name_;
        throw std::runtime_error(comm_open_error.c_str());
    }
    serial_port_handle_->clear(QSerialPort::AllDirections);

    disconnect(serial_port_handle_.get(), &QIODevice::readyRead, this, &CSerialInterface::read);
    disconnect(serial_port_handle_.get(), &QSerialPort::bytesWritten, this, &CSerialInterface::handleBytesWritten);
    disconnect(serial_port_handle_.get(), &QSerialPort::errorOccurred, this, &CSerialInterface::error);

    connect(serial_port_handle_.get(), &QIODevice::readyRead, this, &CSerialInterface::read);
    connect(serial_port_handle_.get(), &QSerialPort::bytesWritten, this, &CSerialInterface::handleBytesWritten);
    connect(serial_port_handle_.get(), &QSerialPort::errorOccurred, this, &CSerialInterface::error);
    port_failed_=false;
}

void CSerialInterface::init(std::string port, unsigned int baud)
{
    Q_UNUSED(baud)

    port_name_ = port;
    open_port();

    if (m_write_timeout){
        if(m_write_timeout->isActive()){
            m_write_timeout->stop();
        }
        m_write_timeout->setSingleShot(true);
        disconnect(m_write_timeout.get(), &QTimer::timeout, this, &CSerialInterface::handleWriteTimeout);
        connect(m_write_timeout.get(), &QTimer::timeout, this, &CSerialInterface::handleWriteTimeout);
    }

    //-------------------------------------------------------
    serial_port_handle_->readAll();
    //-------------------------------------------------------
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    write_begin("<ARST>");
    comnTimeout_=8000;
    if(m_write_timeout) m_write_timeout->start(comnTimeout_);
    write_begin("<LIVE>");
    //-------------------------------------------------------
}

// called when the wait after opening the port is over
void CSerialInterface::start_heartbeat()
{
    disconnect(m_heartbeat_.get(), &QTimer::timeout, this, &CSerialInterface::sendHeartbeat);
    connect(m_heartbeat_.get(), &QTimer::timeout, this, &CSerialInterface::sendHeartbeat);
    m_heartbeat_->start(kheartbeat);

    m_comn_timeout_->setSingleShot(true);
    disconnect(m_comn_timeout_.get(), &QTimer::timeout, this, &CSerialInterface::handleComnTimeout);
    connect(m_comn_timeout_.get(), &QTimer::timeout, this, &CSerialInterface::handleComnTimeout);
    reset_heartbeat_timer();
}

void CSerialInterface::sendHeartbeat()
{
    if(!port_failed_){write_begin("<LIVE>");}
}

bool CSerialInterface::is_idle()
{
    std::lock_guard<std::mutex> guard(mtx_write_queue_);
    return write_queue_.empty() && (comnTimeout_==0);
}

void CSerialInterface::write_begin(const char buffer[])
{
    packet_t pkt;
    unsigned char chksum_lo, chksum_hi, chksum = 0;
    size_t i;

    size_t buf_size = std::strlen(buffer);
    for (i = 0; i < buf_size ; ++i) {
        pkt[i] = buffer[i];
        chksum += buffer[i];
    }
    //add check sum----------------
    chksum_hi = (chksum >> 4) & 0x0F;
    chksum_lo = chksum & 0x0F;
    pkt[i++] = (chksum_hi > 9) ?  chksum_hi += '7' : chksum_hi += '0';
    pkt[i++] = (chksum_lo > 9) ?  chksum_lo += '7' : chksum_lo += '0';
    //add check sum----------------
    pkt[i++] = '\n';
    //add blank-----------------
    for ( ;i <  CSerialInterface::packet_size; ++i) {
        pkt[i] = 0;
    }
    pkt[CSerialInterface::packet_size-1] = char(buf_size + 3); // add packet size.
    //add blank-----------------
    {
        std::lock_guard<std::mutex> guard(mtx_write_queue_);
        write_queue_.push_back(std::make_tuple(pkt,pkt[CSerialInterface::packet_size-1]));
    }
    write();
}

void CSerialInterface::write()
{
    sized_packet_t pkt;
    {
        std::lock_guard<std::mutex> guard_queue(mtx_write_queue_);
        if ((write_queue_.size() == 0)||(m_bytesToWrite!=0)||(comnTimeout_!=0)){
            //            qDebug() << "trx locked: " << m_bytesToWrite << " , " << write_queue_.size();
            return;
        }
        pkt = write_queue_.front();
        m_bytesToWrite += std::get<1>(pkt);
        if(m_write_timeout) m_write_timeout->start(m_bytesToWrite);

        qDebug() << "transmit packet:" << m_bytesToWrite << "," << std::get<0>(pkt).data() ;
        if (log_communication_){
            FILE_LOG(TLogLevel::logTX) << std::get<0>(pkt).data();
        }

        write_queue_.pop_front();
    }

    const qint64 written = serial_port_handle_->write(std::get<0>(pkt).data(),std::get<1>(pkt));
    serial_port_handle_->flush();

    if (written == -1){
        const QString error = tr("Failed to write all data to port %1.\n"
                                 "Error: %2").arg(serial_port_handle_->portName(),
                                       serial_port_handle_->errorString());
        if (on_error){
            on_error(std::string("serial port write error: ") + error.toStdString());
        }
        //        qDebug() << "serial port write error: " <<error;
    }
}

void CSerialInterface::handleBytesWritten(qint64 bytes)
{
    {
        std::lock_guard<std::mutex> guard_queue(mtx_write_queue_);
        m_bytesToWrite -= bytes;
    }
    //    qDebug() << "handleBytesWritten: " <<bytes << ","<<m_bytesToWrite;
}

void CSerialInterface::handleWriteTimeout()
{
    if(comnTimeout_){comnTimeout_=0;write();start_heartbeat();}
    else if (m_bytesToWrite == 0){write();}
    else{
        const QString error = tr("Write operation timed out.\n"
                                 "Error: %1").arg(serial_port_handle_->errorString());
        if (on_error){
            on_error(std::string("serial port writeTimeout error: ") + error.toStdString());
        }
        qDebug() << "serial port writeTimeout error: " <<error;
    }
}

void CSerialInterface::error(QSerialPort::SerialPortError error)
{
    std::string err;
    switch(error){
    case QSerialPort::NoError:
        err = " NoError ";
        break;
    case QSerialPort::DeviceNotFoundError:
        err = " DeviceNotFoundError ";
        break;
    case QSerialPort::PermissionError:
        err = " PermissionError ";
        break;
    case QSerialPort::OpenError:
        err = " OpenError ";
        break;
    case QSerialPort::ParityError:
        err = " ParityError ";
        break;
    case QSerialPort::FramingError:
        err = " FramingError ";
        break;
    case QSerialPort::BreakConditionError:
        err = " BreakConditionError ";
        break;
    case QSerialPort::WriteError:
        err = " WriteError ";
        break;
    case QSerialPort::ReadError:
        err = " ReadError ";
        break;
    case QSerialPort::ResourceError:
        port_failed_=true; // cable or adapter removed
        err = " ResourceError ";
        break;
    case QSerialPort::UnsupportedOperationError:
        err = " UnsupportedOperationError ";
        break;
    case QSerialPort::UnknownError:
        err = " UnknownError ";
        break;
    case QSerialPort::TimeoutError:
        err = " TimeoutError ";
        break;
    case QSerialPort::NotOpenError:
        err = " NotOpenError ";
        break;
    }

    if (on_error){
        on_error(std::string("serial port error: ") + err);
    }
}

void CSerialInterface::read()
{
    if (serial_port_handle_->canReadLine()){
        std::string packet = serial_port_handle_->readLine().toStdString();
        qDebug() << "received packet: " << packet.c_str();
        read_completion_handler(packet);
    }
}

void CSerialInterface::read_completion_handler(std::string packet)
{
    bool checksum_matched = true;
    std::string packet_process;

    // validate packet size
    if ((packet.size() < 4) || (packet.size() > 500) || packet[0]!='<'){
        FILE_LOG(TLogLevel::logERROR) << packet << " paket error: " << packet.size();
        qDebug() << "paket error: " <<  packet.c_str();
        read();
        return;
    }
    packet.pop_back();
    // validate check sum ---------------
    unsigned char chksum_lo, chksum_hi, chksum = 0;
    int i;
    for (i = 0; i < (packet.size() - 2); ++i) {
        chksum += packet[i];
        packet_process += packet[i];
    }

    chksum_hi = (chksum >> 4) & 0x0F;
    chksum_lo = chksum & 0x0F;
    unsigned char chksum_lo_bkp, chksum_hi_bkp;
    chksum_lo_bkp = (chksum_hi > 9) ?  chksum_hi += '7' : chksum_hi += '0';
    chksum_hi_bkp = (chksum_lo > 9) ?  chksum_lo += '7' : chksum_lo += '0';

    if ((packet[i++] != chksum_lo_bkp) ||   // get ascii
        (packet[i++] != chksum_hi_bkp)) {
        FILE_LOG(TLogLevel::logERROR) << packet << " [CHECKSUM FAILED]";
        qDebug() << "CHECKSUM FAILED :" <<packet.c_str();
        checksum_matched = false;
    }
    // validate check sum --------------

    if (checksum_matched == true) {
        if (packet_process == "<LIVE>") {
            if (log_heart_beat_){
                FILE_LOG(TLogLevel::logRX) << packet;
            }                // for debug
            reset_heartbeat_timer();
            if(link_lost_){
                link_lost_=false;
                if(on_link_restored){on_link_restored();}
            }
        } else if (on_read) {
            if (log_communication_){
                FILE_LOG(TLogLevel::logRX) << packet;
            }
            on_read(packet_process);
        }
    }
    read();
}

void CSerialInterface::reset_heartbeat_timer()
{
    if(m_comn_timeout_){
        if(m_comn_timeout_->isActive()){
            m_comn_timeout_->stop();
        }
        m_comn_timeout_->start(kcomnTimeout);
    }
}

// No LIVE from the card for 3 s. Runs again every 3 s until the link is back.
void CSerialInterface::handleComnTimeout()
{
    if(!link_lost_){
        link_lost_=true;
        if (on_error){
            on_error(std::string("serial port communication timeout"));
        }
        if(on_link_lost){on_link_lost();}
    }

    if(port_failed_){
        {   // old commands must not reach the card later
            std::lock_guard<std::mutex> guard_queue(mtx_write_queue_);
            write_queue_.clear();
            m_bytesToWrite=0;
        }
        try{
            open_port();
        }catch(std::exception&){
            port_failed_=true; // not there yet, try again next time
        }
    }

    reset_heartbeat_timer();
}

void CSerialInterface::fini()
{
    if(m_heartbeat_){
        m_heartbeat_->stop();
        m_heartbeat_.reset();
    }
    if(m_comn_timeout_){
        m_comn_timeout_->stop();
        m_comn_timeout_.reset();
    }
    if(m_write_timeout){
        m_write_timeout->stop();
        m_write_timeout.reset();
    }

    if (serial_port_handle_) {
        if(serial_port_handle_->isOpen()){
            serial_port_handle_->close();
        }
        serial_port_handle_.reset();
    }
}

CSerialInterface::~CSerialInterface()
{
    fini();
}
