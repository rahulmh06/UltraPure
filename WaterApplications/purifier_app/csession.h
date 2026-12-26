#ifndef CSESSION_H
#define CSESSION_H

#include <QObject>
#include "type2control.h"
#include "conductivity.h"
#include "level.h"
#include "mname.h"
#include "alarm.h"

class CSession : public QObject
{
    Q_OBJECT

    enum{FEEDWATER=0,REVERSEOSM,TYPE_II,TANK,TYPE_I,MAX_CTSIZE};

    Q_PROPERTY(QString tocC READ tocC WRITE setTocC NOTIFY tocCChanged)
    Q_PROPERTY(QString tocT READ tocT WRITE setTocT NOTIFY tocTChanged)

    static CSession* s_instance;

public:
    static CSession* instance();
    static void finish();
    void start (int argc, char* argv[]);
     ~CSession();
    const QString &tocC() const;
    void setTocC(const QString &newTocC);
    const QString &tocT() const;
    void setTocT(const QString &newTocT);

private:
    explicit  CSession();

public slots:
    void start_t2_system();
    void stop_t2_system();
    void start_t2_rinse_system();
    void stop_t2_rinse_system();
    void start_t2_service_run();
    void stop_t2_service_run();
    // void start_t2_recirculation();
    // void stop_t2_recirculation();

signals:
    void update_date_time(QString date, QString time);
    void tocCChanged();
    void tocTChanged();

public:
    type2Control    t2_control_;
    conductivity    conductivity_;
    level           level_;
    mname           sys_enable_;
    alarm           alarm_;
private:
    QString m_tocC;
    QString m_tocT;

};

#endif // CSESSION_H
