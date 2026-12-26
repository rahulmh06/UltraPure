#ifndef TYPE2CONTROL_H
#define TYPE2CONTROL_H

#include <QObject>
#include <map>

#include "../include/SDIO/iosyscontrol.h"

class type2Control : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString t2Status READ t2Status WRITE setT2Status NOTIFY t2StatusChanged)
    Q_PROPERTY(QString t2Timing READ t2Timing WRITE setT2Timing NOTIFY t2TimingChanged)

    Q_PROPERTY(QString recirculation READ recirculation WRITE setRecirculation NOTIFY recirculationChanged)

public:
    explicit type2Control(QObject *parent = nullptr);
    ~type2Control();
    void start();
    void stop();
    void rinse_start();
    void rinse_stop();
    void service_run_start();
    void service_run_stop();
    void recirculation_start();
    void recirculation_stop();

    void io_event_handler(IOSysControl::IO_EVENT event, std::string info);

    const QString &t2Status() const;
    void setT2Status(QString newT2Status);
    const QString &t2Timing() const;
    void setT2Timing(QString newT2Timing);
    const QString &recirculation() const;
    void setRecirculation(QString newRecirculation);

    void init();

// private:

signals:
    void t2StatusChanged();
    void t2TimingChanged();
    void recirculationChanged();

public slots:
    void systemRecirculation_on();
    void systemRecirculation_off();

private:
    std::map<std::string, std::string> state_map_;
    QString m_t2Status;
    QString m_t2Timing;
    QString m_recirculation;

};

#endif // TYPE2CONTROL_H
