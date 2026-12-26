#include "mname.h"

#include "../include/settingsadapter.h"
#include "../include/configuration.h"

mname::mname()
    :m_nameVal(0)
{
    init();
}

mname::~mname()
{

}

void mname::init()
{

    std::map<std::string, std::string>mname_map;
    std::string m_name;
    try{
        settingsAdapter::read_string(m_name,CFG_SYS_SYSTEM_NAME);
        settingsAdapter::read_map(mname_map,CFG_SYS_SYSTEM_NAME_MAP);
        for (auto i : mname_map){
            mname_map_[i.first] =std::stoi(i.second );
        }
    }catch(...){
        m_name ="0";
        mname_map_["0"]=0;
        mname_map_["1"]=0;
        mname_map_["2"]=0;
        mname_map_["3"]=0;
        mname_map_["4"]=0;
        mname_map_["5"]=0;
        mname_map_["6"]=0;
        mname_map_["7"]=0;
        mname_map_["8"]=0;
        mname_map_["9"]=0;
        mname_map_["10"]=0;
    }

    setSysName(QString::fromStdString(m_name));
}

void mname::savemName(QString mname)
{
    mname_map_[mname.toStdString()] = m_nameVal;
}

void mname::exit()
{
    std::map<std::string, std::string>mname_map;
    settingsAdapter::write_string(m_sysName.toStdString(),CFG_SYS_SYSTEM_NAME);
    for (auto &i : mname_map_){
        mname_map[i.first] =std::to_string(i.second );
    }
    settingsAdapter::write_map(mname_map,CFG_SYS_SYSTEM_NAME_MAP);
}

void mname::laodmName(QString mname)
{
    unsigned int m_nameVal = 0;
    if(mname_map_.count(mname.toStdString())){m_nameVal = mname_map_[mname.toStdString()];}
    if(m_nameVal & 1<< FEEDWATERSENCE_EN){ setFeedWaterSense("Y");}else{setFeedWaterSense("N");}
    if(m_nameVal & 1<< FEEDWATERCOND_EN){ setFeedWaterCond("Y");}else{setFeedWaterCond("N");}
    if(m_nameVal & 1<< ROWATERCOND_EN){ setRoWaterCond("Y");}else{setRoWaterCond("N");}
    if(m_nameVal & 1<< TYPEIICOND_EN){ setTypeIICond("Y");}else{setTypeIICond("N");}
    if(m_nameVal & 1<< TANKLEVEL_EN){ setTankLevel("Y");}else{setTankLevel("N");}
    if(m_nameVal & 1<< TYPEICOND_EN){ setTypeICond("Y");}else{setTypeICond("N");}
    if(m_nameVal & 1<< EDIPRESENT_EN){ setEDIPresent("Y");}else{setEDIPresent("N");}
    if(m_nameVal & 1<< UVPRESENT_EN){ setUVPresent("Y");}else{setUVPresent("N");}
    if(m_nameVal & 1<< VOLUMEDISPENCE_EN){ setVolumeDisp("Y");}else{setVolumeDisp("N");}
    if(m_nameVal & 1<< PRESSURESENSE_EN){ setPressureSence("Y");}else{setPressureSence("N");}
    if(m_nameVal & 1<< FLOWMETER_EN){ setFlowMeter("Y");}else{setFlowMeter("N");}
    if(m_nameVal & 1<< EXTERNAL24V_EN){ setExt24V("Y");}else{setExt24V("N");}
    if(m_nameVal & 1<< TOTALFLOWGEN_EN){ setTotalFlowGen("Y");}else{setTotalFlowGen("N");}
    if(m_nameVal & 1<< TOTALVOLUME_EN){ setTotalVolume("Y");}else{setTotalVolume("N");}
    if(m_nameVal & 1<< ALARMSHOW_EN){ setAlarmShow("Y");}else{setAlarmShow("N");}
    if(m_nameVal & 1<< TOC_EN){ setTOC("Y");}else{setTOC("N");}
    if(m_nameVal & 1<< TANKCOND_EN){ setTankCond("Y");}else{setTankCond("N");}
}

const QString &mname::sysName() const
{
    return m_sysName;
}

void mname::setSysName(QString newsysName)
{
    // if (m_sysName == newsysName)
    //     return;
    savemName(m_sysName);
    m_sysName = newsysName;
    emit sysNameChanged();
    laodmName(newsysName);
}

const QString &mname::feedWaterSense() const
{
    return m_feedWaterSense;
}

void mname::setFeedWaterSense(QString newfeedWaterSense)
{
    if (m_feedWaterSense == newfeedWaterSense)
        return;
    m_feedWaterSense = newfeedWaterSense;

    if(newfeedWaterSense=="Y"){
        m_nameVal |= 1<< FEEDWATERSENCE_EN;
    }else{
        m_nameVal &= ~(1<< FEEDWATERSENCE_EN);
    }

    emit feedWaterSenseChanged();
}

const QString &mname::feedWaterCond() const
{
    return m_feedWaterCond;
}

void mname::setFeedWaterCond(QString newfeedWaterCond)
{
    if (m_feedWaterCond == newfeedWaterCond)
        return;
    m_feedWaterCond = newfeedWaterCond;

    if(newfeedWaterCond=="Y"){
        m_nameVal |= 1<< FEEDWATERCOND_EN;
    }else{
        m_nameVal &= ~(1<< FEEDWATERCOND_EN);
    }

    emit feedWaterCondChanged();
}

const QString &mname::roWaterCond() const
{
    return m_roWaterCond;
}

void mname::setRoWaterCond(QString newroWaterCond)
{
    if (m_roWaterCond == newroWaterCond)
        return;
    m_roWaterCond = newroWaterCond;

    if(newroWaterCond=="Y"){
        m_nameVal |= 1<< ROWATERCOND_EN;
    }else{
        m_nameVal &= ~(1<< ROWATERCOND_EN );
    }

    emit roWaterCondChanged();
}

const QString &mname::typeIICond() const
{
    return m_typeIICond;
}

void mname::setTypeIICond(QString newtypeIICond)
{
    if (m_typeIICond == newtypeIICond)
        return;
    m_typeIICond = newtypeIICond;

    if(newtypeIICond=="Y"){
        m_nameVal |= 1<< TYPEIICOND_EN ;
    }else{
        m_nameVal &= ~(1<< TYPEIICOND_EN );
    }

    emit typeIICondChanged();
}

const QString &mname::tankLevel() const
{
    return m_tankLevel;
}

void mname::setTankLevel(QString newtankLevel)
{
    if (m_tankLevel == newtankLevel)
        return;
    m_tankLevel = newtankLevel;

    if(newtankLevel=="Y"){
        m_nameVal |= 1<< TANKLEVEL_EN ;
    }else{
        m_nameVal &= ~(1<< TANKLEVEL_EN );
    }

    emit tankLevelChanged();
}

const QString &mname::typeICond() const
{
    return m_typeICond;
}

void mname::setTypeICond(QString newtypeICond)
{
    if (m_typeICond == newtypeICond)
        return;
    m_typeICond = newtypeICond;

    if(newtypeICond=="Y"){
        m_nameVal |= 1<< TYPEICOND_EN ;
    }else{
        m_nameVal &= ~(1<< TYPEICOND_EN );
    }

    emit typeICondChanged();
}

const QString &mname::EDIPresent() const
{
    return m_EDIPresent;
}

void mname::setEDIPresent(QString newEDIPresent)
{
    if (m_EDIPresent == newEDIPresent)
        return;
    m_EDIPresent = newEDIPresent;

    if(newEDIPresent=="Y"){
        m_nameVal |= 1<< EDIPRESENT_EN ;
    }else{
        m_nameVal &= ~(1<< EDIPRESENT_EN );
    }

    emit EDIPresentChanged();
}

const QString &mname::UVPresent() const
{
    return m_UVPresent;
}

void mname::setUVPresent(QString newUVPresent)
{
    if (m_UVPresent == newUVPresent)
        return;
    m_UVPresent = newUVPresent;

    if(newUVPresent=="Y"){
        m_nameVal |= 1<< UVPRESENT_EN ;
    }else{
        m_nameVal &= ~(1<< UVPRESENT_EN );
    }

    emit UVPresentChanged();
}

const QString &mname::volumeDisp() const
{
    return m_volumeDisp;
}

void mname::setVolumeDisp(QString newvolumeDisp)
{
    if (m_volumeDisp == newvolumeDisp)
        return;
    m_volumeDisp = newvolumeDisp;

    if(newvolumeDisp=="Y"){
        m_nameVal |= 1<< VOLUMEDISPENCE_EN ;
    }else{
        m_nameVal &= ~(1<< VOLUMEDISPENCE_EN );
    }

    emit volumeDispChanged();
}

const QString &mname::pressureSence() const
{
    return m_pressureSence;
}

void mname::setPressureSence(QString newpressureSence)
{
    if (m_pressureSence == newpressureSence)
        return;
    m_pressureSence = newpressureSence;

    if(newpressureSence=="Y"){
        m_nameVal |= 1<< PRESSURESENSE_EN ;
    }else{
        m_nameVal &= ~(1<< PRESSURESENSE_EN );
    }

    emit pressureSenceChanged();
}

const QString &mname::flowMeter() const
{
    return m_flowMeter;
}

void mname::setFlowMeter(QString newflowMeter)
{
    if (m_flowMeter == newflowMeter)
        return;
    m_flowMeter = newflowMeter;

    if(newflowMeter=="Y"){
        m_nameVal |= 1<< FLOWMETER_EN ;
    }else{
        m_nameVal &= ~(1<< FLOWMETER_EN );
    }

    emit flowMeterChanged();
}

const QString &mname::ext24V() const
{
    return m_ext24V;
}

void mname::setExt24V(QString newext24V)
{
    if (m_ext24V == newext24V)
        return;
    m_ext24V = newext24V;

    if(newext24V=="Y"){
        m_nameVal |= 1<< EXTERNAL24V_EN ;
    }else{
        m_nameVal &= ~(1<< EXTERNAL24V_EN );
    }

    emit ext24VChanged();
}

const QString &mname::totalFlowGen() const
{
    return m_totalFlowGen;
}

void mname::setTotalFlowGen(QString newtotalFlowGen)
{
    if (m_totalFlowGen == newtotalFlowGen)
        return;
    m_totalFlowGen = newtotalFlowGen;

    if(newtotalFlowGen=="Y"){
        m_nameVal |= 1<< TOTALFLOWGEN_EN ;
    }else{
        m_nameVal &= ~(1<< TOTALFLOWGEN_EN );
    }

    emit totalFlowGenChanged();
}

const QString &mname::totalVolume() const
{
    return m_totalVolume;
}

void mname::setTotalVolume(QString newtotalVolume)
{
    if (m_totalVolume == newtotalVolume)
        return;
    m_totalVolume = newtotalVolume;

    if(newtotalVolume=="Y"){
        m_nameVal |= 1<< TOTALVOLUME_EN ;
    }else{
        m_nameVal &= ~(1<< TOTALVOLUME_EN );
    }

    emit totalVolumeChanged();
}

const QString &mname::alarmShow() const
{
    return m_alarmShow;
}

void mname::setAlarmShow(QString newalarmShow)
{
    if (m_alarmShow == newalarmShow)
        return;
    m_alarmShow = newalarmShow;

    if(newalarmShow=="Y"){
        m_nameVal |= 1<< ALARMSHOW_EN ;
    }else{
        m_nameVal &= ~(1<< ALARMSHOW_EN );
    }

    emit alarmShowChanged();
}

const QString &mname::TOC() const
{
    return m_TOC;
}

void mname::setTOC(QString newsetTOC)
{
    if (m_TOC == newsetTOC)
        return;
    m_TOC = newsetTOC;

    if(newsetTOC=="Y"){
        m_nameVal |= 1<< TOC_EN ;
    }else{
        m_nameVal &= ~(1<< TOC_EN );
    }

    emit TOCChanged();
}

const QString &mname::tankCond() const
{
    return m_tankCond;
}

void mname::setTankCond(QString newtankCond)
{
    if (m_tankCond == newtankCond)
        return;
    m_tankCond = newtankCond;

    if(newtankCond=="Y"){
        m_nameVal |= 1<< TANKCOND_EN ;
    }else{
        m_nameVal &= ~(1<< TANKCOND_EN );
    }

    emit tankCondChanged();

}
