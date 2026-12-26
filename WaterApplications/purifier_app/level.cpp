#include "level.h"
#include <QDebug>
#include "../include/settingsadapter.h"
#include "../include/level_config.h"

level::level(QObject *parent)
    : QObject{parent}
{
    IOSysControl::register_event_handler("LEVEL_IO_EVENT", std::bind(&level::io_event_handler, this, std::placeholders::_1,std::placeholders::_2));
    // init_ui(); // delayed as sdio is not initialised.
}

void level::init_ui()
{
    //read configuration from setting file
    load_level_calibration();
    load_level_setpoints();

    setLevelRaw("0");
}

void level::load_level_calibration()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_EMPTY);
        setLevelEmpty(QString::number(val));
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_FULL);
        setLevelFull(QString::number(val));
    }catch(std::exception&){}
}

void level::load_level_setpoints()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MIN);
        setLevelMin(QString::number(val));

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MAX);
        setLevelMax(QString::number(val));

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_START);
        setLevelStart(QString::number(val));

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_OVERFLOW);
        setLevelOverFlow(QString::number(val));

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_LITERS);
        setLevelLiters(QString::number(val));

    }catch(std::exception&){}
}

void level::save_level_calibration()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_EMPTY);
        if(val != m_levelEmpty.toUInt()){
            settingsAdapter::write_uint(m_levelEmpty.toUInt(), CFG_LEVEL_CALIBRATION_EMPTY);
        }
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_FULL);
        if(val != m_levelFull.toUInt()){
            settingsAdapter::write_uint(m_levelFull.toUInt(), CFG_LEVEL_CALIBRATION_FULL);
        }
    }catch(std::exception&){
        settingsAdapter::write_uint(m_levelEmpty.toUInt(), CFG_LEVEL_CALIBRATION_EMPTY);
        settingsAdapter::write_uint(m_levelFull.toUInt(), CFG_LEVEL_CALIBRATION_FULL);
    }
}

void level::save_level_setpoints()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MIN);
        if(val != m_levelMin.toUInt()){
            settingsAdapter::write_uint(m_levelMin.toUInt(), CFG_LEVEL_SETPOINT_MIN);
        }

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MAX);
        if(val != m_levelMax.toUInt()){
            settingsAdapter::write_uint(m_levelMax.toUInt(), CFG_LEVEL_SETPOINT_MAX);
        }

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_START);
        if(val != m_levelStart.toUInt()){
            settingsAdapter::write_uint(m_levelStart.toUInt(), CFG_LEVEL_SETPOINT_START);
        }

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_OVERFLOW);
        if(val != m_levelOverFlow.toUInt()){
            settingsAdapter::write_uint(m_levelOverFlow.toUInt(), CFG_LEVEL_SETPOINT_OVERFLOW);
        }

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_LITERS);
        if(val != m_levelLiters.toUInt()){
            settingsAdapter::write_uint(m_levelLiters.toUInt(), CFG_LEVEL_SETPOINT_LITERS);
        }
    }catch(std::exception&){
        settingsAdapter::write_uint(m_levelMin.toUInt(), CFG_LEVEL_SETPOINT_MIN);
        settingsAdapter::write_uint(m_levelMax.toUInt(), CFG_LEVEL_SETPOINT_MAX);
        settingsAdapter::write_uint(m_levelStart.toUInt(), CFG_LEVEL_SETPOINT_START);
        settingsAdapter::write_uint(m_levelOverFlow.toUInt(), CFG_LEVEL_SETPOINT_OVERFLOW);
        settingsAdapter::write_uint(m_levelLiters.toUInt(), CFG_LEVEL_SETPOINT_LITERS);
    }
}

void level::saveLvelSettings()
{
    save_level_calibration();
    save_level_setpoints();
}


level::~level()
{
    IOSysControl::clear_event_handler("LEVEL_IO_EVENT");
}

const QString &level::levelPercent() const
{
    return m_levelPercent;
}

void level::setLevelPercent(QString newLevelPercent)
{
    if (m_levelPercent == newLevelPercent)
        return;
    m_levelPercent = newLevelPercent;
    emit levelPercentChanged();
}

const QString &level::levelVolume() const
{
    return m_levelVolume;
}

void level::setLevelVolume(QString newLevelVolume)
{
    if (m_levelVolume == newLevelVolume)
        return;
    m_levelVolume = newLevelVolume;
    emit levelVolumeChanged();
}

const QString &level::levelRaw() const
{
    return m_levelRaw;
}

void level::setLevelRaw(QString newLevelRaw)
{
    if (m_levelRaw == newLevelRaw)
        return;
    m_levelRaw = newLevelRaw;
    emit levelRawChanged();
}

const QString &level::levelEmpty() const
{
    return m_levelEmpty;
}

void level::setLevelEmpty(QString newLevelEmpty)
{
    qDebug() <<"setLevelEmpty" << newLevelEmpty ;
    if (m_levelEmpty == newLevelEmpty)
        return;
    m_levelEmpty = newLevelEmpty;
    IOSysControl::calibrate_level("empty", m_levelEmpty.toInt());
    emit levelEmptyChanged();
}

const QString &level::levelFull() const
{
    return m_levelFull;
}

void level::setLevelFull(QString newLevelFull)
{
    if (m_levelFull == newLevelFull)
        return;
    m_levelFull = newLevelFull;
    IOSysControl::calibrate_level("full", m_levelFull.toInt());
    emit levelFullChanged();
}

const QString &level::levelStart() const
{
    return m_levelStart;
}

void level::setLevelStart(QString newLevelStart)
{
    if (m_levelStart == newLevelStart)
        return;
    m_levelStart = newLevelStart;
    IOSysControl::calibrate_level("start", m_levelStart.toInt());
    emit levelStartChanged();
}

const QString &level::levelMax() const
{
    return m_levelMax;
}

void level::setLevelMax(QString newLevelMax)
{
    if (m_levelMax == newLevelMax)
        return;
    m_levelMax = newLevelMax;
    IOSysControl::calibrate_level("max", m_levelMax.toInt());
    emit levelMaxChanged();

}

const QString &level::levelMin() const
{
    return m_levelMin;
}

void level::setLevelMin(QString newLevelMin)
{
    if (m_levelMin == newLevelMin)
        return;
    m_levelMin = newLevelMin;
    IOSysControl::calibrate_level("min", m_levelMin.toInt());
    emit levelMinChanged();
}

const QString &level::levelOverFlow() const
{
    return m_levelOverFlow;
}

void level::setLevelOverFlow(QString newLevelOverFlow)
{
    if (m_levelOverFlow == newLevelOverFlow)
        return;
    m_levelOverFlow = newLevelOverFlow;
    emit levelOverFlowChanged();
}

const QString &level::levelLiters() const
{
    return m_levelLiters;
}

void level::setLevelLiters(QString newLevelLiters)
{
    if (m_levelLiters == newLevelLiters)
        return;
    m_levelLiters = newLevelLiters;
    emit levelLitersChanged();

}

void level::io_event_handler(IOSysControl::IO_EVENT event, std::string info)
{
    //<PL00|0000|01761|>
    if((event == IOSysControl::IO_EVENT::MEASURED_LEVEL)&&(info.size()==18)){
        try{
            qDebug() << "level%: " << info.substr(6,4).c_str() << "level Raw: " << info.substr(11,5).c_str();
            float percent = std::stof(info.substr(6,4))/10.0;
            setLevelPercent(QString::number(percent)+"%");
            setLevelRaw(QString::number(std::stoi(info.substr(11,5))));
            // float volume = std::stof(info.substr(11,4)+"Ltrs")/10.0;
            // setLevelVolume(QString::number(volume));
        }catch(...){}
    }
}
