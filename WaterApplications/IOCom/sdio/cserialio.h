#ifndef CSERIALIO_H
#define CSERIALIO_H

#include <string>
#include <cstring>
#include <deque>
#include <QSerialPort>
#include <memory>
#include <array>
#include <tuple>
#include <functional>
#include <QObject>
#include <mutex>
#include <QTimer>

#define NONCOPYABLE(Type) Type(const Type&)=delete; Type& operator=(const Type&)=delete

class CSerialInterface : public QObject, std::enable_shared_from_this<CSerialInterface>
{
    Q_OBJECT
    NONCOPYABLE(CSerialInterface);
public:
    enum {packet_size = 17, heart_beat_interval_ms=3000};

private:
    typedef std::shared_ptr<QTimer>                         deadline_timer_t;
    typedef std::shared_ptr<QSerialPort>                    handle_t;
    typedef std::array<char, packet_size>                   packet_t;
    typedef std::tuple<packet_t, size_t>                    sized_packet_t;
    typedef std::deque<sized_packet_t>                      queue_t;

public:
    CSerialInterface();
    void init(std::string port, unsigned int baud = 115200);
    void fini();
    std::vector<std::string> get_port_list(){return port_list_;}
    inline CSerialInterface& operator<<(const char* buffer){
        write_begin(buffer);
        return *this;
    }
    ~CSerialInterface();
    std::function<void(std::string)>  on_read;
    std::function<void(std::string)>  on_error;

private:
    void read_completion_handler(std::string packet);
    void write_begin(const char buffer[]);
    void reset_heartbeat_timer();

private slots:
    void read();
    void write();
    void error(QSerialPort::SerialPortError error);
    void handleBytesWritten(qint64 bytes);
    void handleWriteTimeout();
    void handleComnTimeout();

private:
    handle_t                    serial_port_handle_=nullptr;
    queue_t                     write_queue_;
    std::mutex                  mtx_write_queue_;

    bool                        hartbeat_=false;
    bool                        log_communication_=false;
    bool                        log_heart_beat_=false;
    bool                        reply_heart_beat_=false;

    mutable qint64              m_bytesToWrite = 0;
    deadline_timer_t            m_write_timeout = nullptr;
    deadline_timer_t            m_comn_timeout_ = nullptr;
    std::vector<std::string>    port_list_;
    unsigned int                comnTimeout_;
};

#endif // CSERIALIO_H
