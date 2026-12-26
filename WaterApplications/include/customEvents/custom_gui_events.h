#ifndef CUSTOM_GUI_EVENTS
#define CUSTOM_GUI_EVENTS

#include <QEvent>

const QEvent::Type EVENT_IO_CONNECTED       = static_cast<QEvent::Type>(QEvent::User + 1);
const QEvent::Type EVENT_IO_DISCONNECTED    = static_cast<QEvent::Type>(QEvent::User + 2);
const QEvent::Type EVENT_LEAK_ALARM_INTERRUPT = static_cast<QEvent::Type>(QEvent::User + 3);
const QEvent::Type EVENT_UVFB_ALARM_INTERRUPT = static_cast<QEvent::Type>(QEvent::User + 4);
const QEvent::Type EVENT_TEMPERATURE_RESISTIVIY_RESULT_INTERRUPT = static_cast<QEvent::Type>(QEvent::User + 5);
const QEvent::Type EVENT_MEASURED_LEVEL_RESULT_INTERRUPT = static_cast<QEvent::Type>(QEvent::User + 6);
const QEvent::Type EVENT_VERSION_INFO = static_cast<QEvent::Type>(QEvent::User + 7);
const QEvent::Type EVENT_TYPE_2_STATE_STATUS_INTERRUPT = static_cast<QEvent::Type>(QEvent::User + 8);
const QEvent::Type EVENT_PRESURE_LOW_ALARM_INTERRUPT = static_cast<QEvent::Type>(QEvent::User + 9);

class CMessageIOConnected: public QEvent{
public:
    CMessageIOConnected(const std::string &info)
        : QEvent(EVENT_IO_CONNECTED)
        ,info_(info){}
    const std::string info_;
};

class CMessageIODisconnected: public QEvent{
public:
    CMessageIODisconnected(const std::string &info)
        : QEvent(EVENT_IO_DISCONNECTED)
        ,info_(info){}
    const std::string info_;
};

class CMessageLeakAlarmInterrupt: public QEvent{
public:
    CMessageLeakAlarmInterrupt(const std::string& alarm_id)
        : QEvent(EVENT_LEAK_ALARM_INTERRUPT)
        , alarm_id_(alarm_id){}
    const std::string alarm_id_;
};

class CMessageuvfbAlarmInterrupt: public QEvent{
public:
    CMessageuvfbAlarmInterrupt(const std::string& alarm_id)
        : QEvent(EVENT_UVFB_ALARM_INTERRUPT)
        , alarm_id_(alarm_id){}
    const std::string alarm_id_;
};

class CMessagepressureLowAlarmInterrupt: public QEvent{
public:
    CMessagepressureLowAlarmInterrupt(const std::string& alarm_id)
        : QEvent(EVENT_PRESURE_LOW_ALARM_INTERRUPT)
        , alarm_id_(alarm_id){}
    const std::string alarm_id_;
};

class CMessageVersionInfo: public QEvent{
public:
    CMessageVersionInfo(const std::string& vInfo)
        : QEvent(EVENT_VERSION_INFO)
        , vInfo_(vInfo){}
    const std::string vInfo_;
};

class CMessageTemperatureResistivityInterrupt: public QEvent{
public:
    CMessageTemperatureResistivityInterrupt(const std::string& result)
        : QEvent(EVENT_TEMPERATURE_RESISTIVIY_RESULT_INTERRUPT)
        , temp_res_(result){}
    const std::string temp_res_;
};

class CMessageMeasuredLevelInterrupt: public QEvent{
public:
    CMessageMeasuredLevelInterrupt(const std::string& result)
        : QEvent(EVENT_MEASURED_LEVEL_RESULT_INTERRUPT)
        , level_(result){}
    const std::string level_;
};

class CMessageType2StateStatusInterrupt: public QEvent{
public:
    CMessageType2StateStatusInterrupt(const std::string& result)
        : QEvent(EVENT_TYPE_2_STATE_STATUS_INTERRUPT)
        , t2_state_(result){}
    const std::string t2_state_;
};

#endif // CUSTOM_GUI_EVENTS

