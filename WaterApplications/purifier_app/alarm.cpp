#include "alarm.h"

#include <QDebug>

alarm::alarm(QObject *parent)
    : QObject{parent}
{
    IOSysControl::register_event_handler("ALARM_IO_EVENT", std::bind(&alarm::io_event_handler, this, std::placeholders::_1,std::placeholders::_2));

    init();
}

alarm::~alarm()
{
    IOSysControl::clear_event_handler("ALARM_IO_EVENT");
}

void alarm::init()
{
    alarm_gen_map_["<AL01>"]="Leak 1";
    alarm_gen_map_["<AL02>"]="Leak 2";

    alarm_rst_map_["Leak 1"] = "<RL01>";
    alarm_rst_map_["Leak 2"] = "<RL02>";
    setAlarmInfo("No Alarm");

}
void alarm::io_event_handler(IOSysControl::IO_EVENT event, std::string info)
{
    //  <AL01>
    if((event == IOSysControl::IO_EVENT::LEAK_ALARM)&&(info.size()==6)){
        std::string alrm =alarm_gen_map_[info];
        alrm_.push_back(alrm);
        setAlarmInfo(QString::fromStdString(alrm));
        qDebug() << "leak alarm generated";
        // report to UI
        // currntly only last alarm visible.
        // on reset clear all alarms
    }
}

const QString &alarm::alarmInfo() const
{
    return m_alarmInfo;
}

void alarm::setAlarmInfo(QString newAlarmInfo)
{
    if (m_alarmInfo == newAlarmInfo)
        return;
    m_alarmInfo = newAlarmInfo;
    emit alarmInfoChanged();
}

void alarm::reset_alarms()
{
    for(auto &a : alrm_){
        qDebug() << "alarm acknoledged " << a.c_str() << ", " << alarm_rst_map_[a].c_str();
        IOSysControl::reset_alarm(alarm_rst_map_[a]);
    }
    setAlarmInfo("No Alarm");
}
