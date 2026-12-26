#include "type2control.h"

#include <QDebug>
#include "../include/SDIO/iosyscontrol.h"
#include "../include/settingsadapter.h"
#include "../include/t2_config.h"

type2Control::type2Control(QObject *parent)
    : QObject{parent}
{
    IOSysControl::register_event_handler("TYPE2_SYS_EVENT", std::bind(&type2Control::io_event_handler, this, std::placeholders::_1,std::placeholders::_2));
}

type2Control::~type2Control()
{
    IOSysControl::clear_event_handler("TYPE2_SYS_EVENT");
}

void type2Control::init()
{

    // state_map_["00"] =    "StandBy" ; //"ST_IDLE";
    // state_map_["01"] =     "StandBy." ; //"ST_COMPLETED";
    // state_map_["02"] =     "StandBy.." ; //"ST_FAILED";

    // state_map_["03"] =     "StandBy..." ; //"ST_START_PUREWATER";
    // state_map_["04"] =     "StandBy...." ; //"ST_WAIT_FOR_START_PUREWATER";

    // state_map_["05"] =     "Pressue Checking";//"ST_BUILD_PRESSURE";
    // state_map_["06"] =     "Rinsing.";//"ST_RINSING";
    // state_map_["07"] =     "Rinsing..";//"ST_DIVERSION";
    // state_map_["08"] =     "Rinsing...";//"ST_PERMEATE";

    // state_map_["09"] =     "Tank Filling";//"ST_PRODUCTION";
    // state_map_["10"] =     "Tank Filling.";//"ST_WAIT_FOR_PRODUCTION";

    // state_map_["99"] =     "ST_MAX_STATES";

    state_map_["00"] =    "IDLE" ; //"ST_IDLE";
    state_map_["01"] =     "STBY" ; //"ST_COMPLETED";
    state_map_["02"] =     "FWTR" ; //"ST_FAILED";

    state_map_["03"] =     "RINS" ; //"ST_START_PUREWATER";
    state_map_["04"] =     "DVRN" ; //"ST_WAIT_FOR_START_PUREWATER";

    state_map_["05"] =     "PRMT";//"ST_BUILD_PRESSURE";
    state_map_["06"] =     "PROD";//"ST_RINSING";

    state_map_["99"] =     "ST_MAX_STATES";

    setT2Status(QString::fromStdString(state_map_["00"]));
    setT2Timing("0000");

    // temperature compensation
    std::string recirculation="OFF";
    try{
        settingsAdapter::read_string(recirculation,CFG_T2_RECIRCULATION);
    }catch(...){}

    if(recirculation=="ON"){
        systemRecirculation_on();
    }else{
        systemRecirculation_off();
    }
}

void type2Control::start()
{
    qDebug() << "type 2 system started" ;
    IOSysControl::set_productionMode("ON");
}

void type2Control::stop()
{
    qDebug() << "type 2 system stopped" ;
    IOSysControl::set_productionMode("OFF");
}

void type2Control::rinse_start()
{
    qDebug() << "type 2 system rinsing started" ;
    IOSysControl::set_productionMode("RNSON");
}

void type2Control::rinse_stop()
{
    qDebug() << "type 2 system rinsing stopped" ;
    IOSysControl::set_productionMode("RNSOFF");
}

void type2Control::service_run_start()
{
    qDebug() << "type 2 system service run started" ;
    IOSysControl::set_productionMode("SRUNON");
}

void type2Control::service_run_stop()
{
    qDebug() << "type 2 system service run stopped" ;
    IOSysControl::set_productionMode("SRUNOFF");
}

void type2Control::recirculation_start()
{
    qDebug() << "type 2 recirculation started" ;
    // IOSysControl::set_productionMode("RECON");
}

void type2Control::recirculation_stop()
{
    qDebug() << "type 2 recirculation stopped" ;
    // IOSysControl::set_productionMode("RECOFF");
}


void type2Control::io_event_handler(IOSysControl::IO_EVENT event, std::string info)
{
    if(event == IOSysControl::IO_EVENT::EVENT_LINK_LOST){
        setT2Status("NO LINK");
        return;
    }
    if(event == IOSysControl::IO_EVENT::EVENT_LINK_RESTORED){
        setT2Status(QString::fromStdString(state_map_["00"])); // until the card reports
        return;
    }

    //<2{02|00|007|>
    if((event == IOSysControl::IO_EVENT::TYPE2_STATE_STATUS)&&(info.size()==14)){
        // qDebug() << "t2_state: " << state_map_[info.substr(3,2)].c_str() << "t2 time: " << info.substr(9,3).c_str();
        QString t2State = QString::fromStdString(state_map_[info.substr(3,2)]);
        t2State += QString(",") + QString::fromStdString(info.substr(9,3));
        if(info.substr(6,2) !="00"){
            int error =  std::stoi( info.substr(6,2));
            if(error & 0x01){
                t2State += "NFW";
            }
            if(error & 0x02){
                t2State += "GFW";
            }
            if(error & 0x04){
                t2State += "UF";
            }
            if(error & 0x08){
                t2State += "OF";
            }
            if(error & 0x10){
                t2State += "UP";
            }
            if(error & 0x20){
                t2State += "OP";
            }
            if(error & 0x40){
                t2State += "BY";
            }

        }
        setT2Status(t2State);
        setT2Timing(QString::fromStdString(info.substr(9,3)));
    }
}

const QString &type2Control::t2Status() const
{
    return m_t2Status;
}

void type2Control::setT2Status(QString newT2Status)
{
    if (m_t2Status == newT2Status)
        return;
    m_t2Status = newT2Status;
    emit t2StatusChanged();
}

const QString &type2Control::t2Timing() const
{
    return m_t2Timing;
}

void type2Control::setT2Timing(QString newT2Timing)
{
    if (m_t2Timing == newT2Timing)
        return;
    m_t2Timing = newT2Timing;
    emit t2TimingChanged();
}

const QString &type2Control::recirculation() const
{
    return m_recirculation;
}

void type2Control::setRecirculation(QString newRecirculation)
{
    if (m_recirculation == newRecirculation)
        return;
    m_recirculation = newRecirculation;
    emit recirculationChanged();
}

void type2Control::systemRecirculation_on()
{
    std::string stat; // empty if never saved
    try{
        settingsAdapter::read_string(stat, CFG_T2_RECIRCULATION);
    }catch(...){}
    if(stat!="ON"){
        settingsAdapter::write_string("ON", CFG_T2_RECIRCULATION);
    }

    setRecirculation("ON");
    IOSysControl::enable_recirculation("ON");
    qDebug() << "recirculation on";
}

void type2Control::systemRecirculation_off()
{
    std::string stat; // empty if never saved
    try{
        settingsAdapter::read_string(stat, CFG_T2_RECIRCULATION);
    }catch(...){}

    if(stat!="OFF"){
        settingsAdapter::write_string("OFF", CFG_T2_RECIRCULATION);
    }

    setRecirculation("OFF");
    IOSysControl::enable_recirculation("OFF");
    qDebug() << "recirculation off";
}
