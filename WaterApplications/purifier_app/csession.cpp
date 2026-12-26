#include "csession.h"

// #include <iomanip>
// #include <sstream>

CSession *CSession::s_instance = nullptr;

CSession::CSession()
{
}

void CSession::start(int argc, char *argv[])
{
    Q_UNUSED(argc)
    Q_UNUSED(argv)

    try{
        IOSysControl::init();
        level_.init_ui();
        conductivity_.init();
        t2_control_.init();
    }catch(std::exception &e){
       // ui->textEdit_portdata->append(QString::fromStdString(e.what()));
        //qDebug() << e.what();
    }
}

CSession *CSession::instance()
{
    if (s_instance==nullptr){
        s_instance = new CSession;
    }
    return s_instance;
}

void CSession::finish()
{
    IOSysControl::finish();

    if (s_instance){
        delete s_instance;
    }
}

CSession::~CSession()
{
}

const QString &CSession::tocC() const
{
    return m_tocC;
}

void CSession::setTocC(const QString &newTocC)
{
    if (m_tocC == newTocC)
        return;
    m_tocC = newTocC;
    emit tocCChanged();
}


const QString &CSession::tocT() const
{
    return m_tocT;
}

void CSession::setTocT(const QString &newTocT)
{
    if (m_tocT == newTocT)
        return;
    m_tocT = newTocT;
    emit tocTChanged();
}

void CSession::start_t2_system()
{
    t2_control_.start();
}

void CSession::stop_t2_system()
{
    t2_control_.stop();
}

void CSession::start_t2_rinse_system()
{
    t2_control_.rinse_start();
}

void CSession::stop_t2_rinse_system()
{
    t2_control_.rinse_stop();
}

void CSession::start_t2_service_run()
{
    t2_control_.service_run_start();
}

void CSession::stop_t2_service_run()
{
    t2_control_.service_run_stop();
}

// void CSession::start_t2_recirculation()
// {
//     t2_control_.recirculation_start();
// }

// void CSession::stop_t2_recirculation()
// {
//     t2_control_.recirculation_stop();
// }

// void CSession::set_conductivity(std::vector<QString> conductivity, std::vector<QString> temperature)
// {
//     if((conductivity.size() < MAX_CTSIZE)||(temperature.size() < MAX_CTSIZE)){
//         return;
//     }

//     setFeedWaterC(conductivity.at(FEEDWATER));
//     setReverseOsmC(conductivity.at(REVERSEOSM));
//     setType_IIC(conductivity.at(TYPE_II));
//     setTankC(conductivity.at(TANK));
//     setType_IC(conductivity.at(TYPE_I));
//     setFeedWaterT(temperature.at(FEEDWATER));
//     setReverseOsmT(temperature.at(REVERSEOSM));
//     setType_IIT(temperature.at(TYPE_II));
//     setTankT(temperature.at(TANK));
//     setType_IT(temperature.at(TYPE_I));

// }
