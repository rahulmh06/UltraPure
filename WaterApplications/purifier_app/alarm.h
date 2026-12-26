#ifndef ALARM_H
#define ALARM_H

#include <QObject>

#include "../include/SDIO/iosyscontrol.h"

class alarm : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString alarmInfo READ alarmInfo WRITE setAlarmInfo NOTIFY
                   alarmInfoChanged)

public:
    explicit alarm(QObject *parent = nullptr);
    ~alarm();
    void io_event_handler(IOSysControl::IO_EVENT event, std::string info);

    const QString &alarmInfo() const;
    void setAlarmInfo(QString newAlarmInfo);

signals:
    void alarmInfoChanged();

public slots:
    void reset_alarms();

private:
    void init();

private:
    QString m_alarmInfo;
    std::map<std::string, std::string> alarm_gen_map_;
    std::map<std::string, std::string> alarm_rst_map_;
    std::vector<std::string> alrm_;
};

#endif // ALARM_H
