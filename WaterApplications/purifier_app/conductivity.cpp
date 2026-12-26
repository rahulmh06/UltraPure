#include "conductivity.h"

#include <iomanip>
#include <sstream>
#include "csession.h"

#include <QDebug>
#include "../include/settingsadapter.h"
#include "../include/t1_config.h"
#include "../include/t2_config.h"
#include "../include/configuration.h"
// #include "../include/SDIO/iosyscontrol.h"

#define DASH "--"
#define NOT_CONNECTED "OPEN"

conductivity::conductivity(QObject *parent)
    : QObject{parent}
{
    IOSysControl::register_event_handler("CONDUCTIVITY_IO_EVENT", std::bind(&conductivity::io_event_handler, this, std::placeholders::_1,std::placeholders::_2));
}

conductivity::~conductivity()
{
    IOSysControl::clear_event_handler("CONDUCTIVITY_IO_EVENT");
}

void conductivity::init()
{
    // load default for ui

    unsigned int nameval = CSession::instance()->sys_enable_.get_nameVal();
    if(nameval & (1 << FEEDWATERCOND_EN)){
        setFeedWaterC("18200000");
        setFeedWaterT("25.0");
        setFeedWaterU("MΩ");
    }else{
        setFeedWaterC(DASH);
        setFeedWaterT(DASH);
        setFeedWaterU("MΩ");
    }

    if(nameval & (1 << ROWATERCOND_EN)){
        setReverseOsmC("18200000");
        setReverseOsmT("25.0");
        setReverseOsmU("MΩ");
    }else{
        setReverseOsmC(DASH);
        setReverseOsmT(DASH);
        setReverseOsmU("MΩ");
    }

    if(nameval & (1 << TYPEIICOND_EN)){
        setType_IIC("18200000");
        setType_IIT("25.0");
        setType_IIU("MΩ");
    }else{
        setType_IIC(DASH);
        setType_IIT(DASH);
        setType_IIU("MΩ");
    }

    if(nameval & (1 << TANKCOND_EN)){
        setTankC("18200000");
        setTankT("25.0");
        setTankU("MΩ");
    }else{
        setTankC(DASH);
        setTankT(DASH);
        setTankU("MΩ");
    }

    if(nameval & (1 << TYPEICOND_EN)){
        setType_IC("18200000");
        setType_IT("25.0");
        setType_IU("MΩ");
    }else{
        setType_IC(DASH);
        setType_IT(DASH);
        setType_IU("MΩ");
    }

    // link to report data
    prepare_report_function_map();

    // temperature compensation
    std::string temp_comp="OFF";
    try{
        settingsAdapter::read_string(temp_comp,CFG_SYS_TEMP_COMP);
    }catch(...){}

    if(temp_comp=="ON"){
        temperature_comp_on();
    }else{
        temperature_comp_off();
    }
}

void conductivity::prepare_report_function_map()
{
    try{
        unsigned int val;
        // type 2 conductivity
        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_FEED_WATER);
        show_resistivity_[val] = std::bind(&conductivity::setFeedWaterC, this, std::placeholders::_1);
        show_temperature_[val] = std::bind(&conductivity::setFeedWaterT, this, std::placeholders::_1);

        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_REV_OSM);
        show_resistivity_[val] = std::bind(&conductivity::setReverseOsmC, this, std::placeholders::_1);
        show_temperature_[val] = std::bind(&conductivity::setReverseOsmT, this, std::placeholders::_1);

        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_TYPE_2);
        show_resistivity_[val] = std::bind(&conductivity::setType_IIC, this, std::placeholders::_1);
        show_temperature_[val] = std::bind(&conductivity::setType_IIT, this, std::placeholders::_1);

        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_TANK);
        show_resistivity_[val] = std::bind(&conductivity::setTankC, this, std::placeholders::_1);
        show_temperature_[val] = std::bind(&conductivity::setTankT, this, std::placeholders::_1);

        // type 1 conductivity
        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_POINT_OF_USE);
        show_resistivity_[val] = std::bind(&conductivity::setType_IC, this, std::placeholders::_1);
        show_temperature_[val] = std::bind(&conductivity::setType_IT, this, std::placeholders::_1);

    }catch(...){}
}

void conductivity::io_event_handler(IOSysControl::IO_EVENT event, std::string info)
{
    // //  <PR08|250|18200000|>
    if((event == IOSysControl::IO_EVENT::TEMPERATURE_RESISTIVITY)&&(info.size()==20)){
        std::stringstream streamRes, streamTemp;
        try{
            if(show_resistivity_.count(std::stoi(info.substr(3,2)))){
                f_resistivity_t fr = show_resistivity_[std::stoi(info.substr(3,2))];
                std::string str=NOT_CONNECTED;
                if(info.substr(10,8) != "18200000"){
                     str = info.substr(10,8);
                }
                fr(QString::fromStdString(str));
            }

            if(show_temperature_.count(std::stoi(info.substr(3,2)))){
                f_temperature_t ft = show_temperature_[std::stoi(info.substr(3,2))];
                std::string str=NOT_CONNECTED;
                if(info.substr(6,3) != "999"){
                    float temp = std::stoi(info.substr(6,3))/10.0;
                    streamTemp << std::fixed << std::setprecision(1) << temp;
                    str = streamTemp.str();
                }
                ft(QString::fromStdString(str));
            }
        }catch(...){}
    }
}

QString conductivity::get_MegaOhms(const QString &val)
{
    if((val==DASH)||(val==NOT_CONNECTED)){return val;}

    double ohms = val.toDouble()/1000000.0;
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << ohms;
    std::string str = ss.str();
    return QString::fromStdString(str);
}

QString conductivity::get_MicroS(const QString &val)
{
    if((val==DASH)||(val==NOT_CONNECTED)){return val;}

    double microS = 1000000.0/val.toDouble();
    std::stringstream ss;
    ss << std::fixed << std::setprecision(3) << microS;
    std::string str = ss.str();
    return QString::fromStdString(str);
}

const QString &conductivity::feedWaterC() const
{
    return m_feedWaterC;
}

void conductivity::setFeedWaterC(QString newFeedWaterC)
{
    m_raw_feedWaterC = newFeedWaterC;
    newFeedWaterC = (m_feedWaterU == "MΩ")? get_MegaOhms(newFeedWaterC) : get_MicroS(newFeedWaterC);

    if (m_feedWaterC == newFeedWaterC)
        return;
    m_feedWaterC = newFeedWaterC;
    emit feedWaterCChanged();
}

const QString &conductivity::reverseOsmC() const
{
    return m_reverseOsmC;
}

void conductivity::setReverseOsmC(QString newReverseOsmC)
{
    m_raw_reverseOsmC = newReverseOsmC;
    newReverseOsmC = (m_reverseOsmU == "MΩ")? get_MegaOhms(newReverseOsmC) : get_MicroS(newReverseOsmC);

    if (m_reverseOsmC == newReverseOsmC)
        return;
    m_reverseOsmC = newReverseOsmC;
    emit reverseOsmCChanged();
}

const QString &conductivity::type_IIC() const
{
    return m_type_IIC;
}

void conductivity::setType_IIC(QString newType_IIC)
{
    m_raw_type_IIC = newType_IIC;
    newType_IIC = (m_type_IIU == "MΩ")? get_MegaOhms(newType_IIC) : get_MicroS(newType_IIC);

    if (m_type_IIC == newType_IIC)
        return;
    m_type_IIC = newType_IIC;
    emit type_IICChanged();
}

const QString &conductivity::tankC() const
{
    return m_tankC;
}

void conductivity::setTankC(QString newTankC)
{
    m_raw_tankC = newTankC;
    newTankC = (m_tankU == "MΩ")? get_MegaOhms(newTankC) : get_MicroS(newTankC);

    if (m_tankC == newTankC)
        return;
    m_tankC = newTankC;
    emit tankChanged();
}

const QString &conductivity::type_IC() const
{
    return m_type_IC;
}

void conductivity::setType_IC(QString newType_IC)
{
    m_raw_type_IC = newType_IC;
    newType_IC = (m_type_IU == "MΩ")? get_MegaOhms(newType_IC) : get_MicroS(newType_IC);

    if (m_type_IC == newType_IC)
        return;
    m_type_IC = newType_IC;
    emit type_ICChanged();
}

const QString &conductivity::feedWaterT() const
{
    return m_feedWaterT;
}

void conductivity::setFeedWaterT(const QString &newFeedWaterT)
{
    if (m_feedWaterT == newFeedWaterT)
        return;
    m_feedWaterT = newFeedWaterT;
    emit feedWaterTChanged();
}

const QString &conductivity::reverseOsmT() const
{
    return m_reverseOsmT;
}

void conductivity::setReverseOsmT(const QString &newReverseOsmT)
{
    if (m_reverseOsmT == newReverseOsmT)
        return;
    m_reverseOsmT = newReverseOsmT;
    emit reverseOsmTChanged();
}

const QString &conductivity::type_IIT() const
{
    return m_type_IIT;
}

void conductivity::setType_IIT(const QString &newType_IIT)
{
    if (m_type_IIT == newType_IIT)
        return;
    m_type_IIT = newType_IIT;
    emit type_IITChanged();
}

const QString &conductivity::tankT() const
{
    return m_tankT;
}

void conductivity::setTankT(const QString &newTankT)
{
    if (m_tankT == newTankT)
        return;
    m_tankT = newTankT;
    emit tankThanged();
}

const QString &conductivity::type_IT() const
{
    return m_type_IT;
}

void conductivity::setType_IT(const QString &newType_IT)
{
    if (m_type_IT == newType_IT)
        return;
    m_type_IT = newType_IT;
    emit type_ITChanged();
}

const QString &conductivity::feedWaterU() const
{
    return m_feedWaterU;
}

void conductivity::setFeedWaterU(const QString &newFeedWaterU)
{
    if (m_feedWaterU == newFeedWaterU)
        return;
    m_feedWaterU = newFeedWaterU;
    emit feedWaterUChanged();
    setFeedWaterC(m_raw_feedWaterC);
    qDebug() << "setFeedWaterU" << newFeedWaterU;
}

const QString &conductivity::reverseOsmU() const
{
    return m_reverseOsmU;
}

void conductivity::setReverseOsmU(const QString &newReverseOsmU)
{
    if (m_reverseOsmU == newReverseOsmU)
        return;
    m_reverseOsmU = newReverseOsmU;
    emit reverseOsmUChanged();
    setReverseOsmC(m_raw_reverseOsmC);
    qDebug() << "setReverseOsmU" << newReverseOsmU;
}

const QString &conductivity::type_IIU() const
{
    return m_type_IIU;
}

void conductivity::setType_IIU(const QString &newType_IIU)
{
    if (m_type_IIU == newType_IIU)
        return;
    m_type_IIU = newType_IIU;
    emit type_IIUChanged();
    setType_IIC(m_raw_type_IIC);
    qDebug() << "setType_IIU" << newType_IIU;
}

const QString &conductivity::tankU() const
{
    return m_tankU;
}

void conductivity::setTankU(const QString &newTankU)
{
    if (m_tankU == newTankU)
        return;
    m_tankU = newTankU;
    emit tankUhanged();
    setTankC(m_raw_tankC);
    qDebug() << "setTankU" << newTankU;
}

const QString &conductivity::type_IU() const
{
    return m_type_IU;
}

void conductivity::setType_IU(const QString &newType_IU)
{
    if (m_type_IU == newType_IU)
        return;
    m_type_IU = newType_IU;
    emit type_IUChanged();
    setType_IC(m_raw_type_IC);
    qDebug() << "setType_IU" << newType_IU;
}

const QString &conductivity::tempComp() const
{
    return m_tem_comp;
}

void conductivity::setTempComp(const QString &newTemp_comp)
{
    if (m_tem_comp == newTemp_comp)
        return;
    m_tem_comp = newTemp_comp;
    emit tempCompChanged();
}

void conductivity::temperature_comp_on()
{
    std::string stat; // empty if never saved
    try{
        settingsAdapter::read_string(stat,CFG_SYS_TEMP_COMP);
    }catch(...){}

    if(stat!="ON"){
        settingsAdapter::write_string("ON",CFG_SYS_TEMP_COMP);
    }
    setTempComp("ON");

    IOSysControl::enable_temperature_compensation("ON");
    qDebug() << "temperature compensation on";
    // set all compensation for type 2 and type 1
}

void conductivity::temperature_comp_off()
{
    std::string stat; // empty if never saved
    try{
        settingsAdapter::read_string(stat,CFG_SYS_TEMP_COMP);
    }catch(...){}

    if(stat!="OFF"){
        settingsAdapter::write_string("OFF",CFG_SYS_TEMP_COMP);
    }

    setTempComp("OFF");
    IOSysControl::enable_temperature_compensation("OFF");
    qDebug() << "temperature compensation off";
    // set all compensation for type 2 and type 1
}
