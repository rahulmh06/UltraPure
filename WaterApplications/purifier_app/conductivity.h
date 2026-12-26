#ifndef CONDUCTIVITY_H
#define CONDUCTIVITY_H

#include <QObject>
#include <map>
#include <string>

#include "../include/SDIO/iosyscontrol.h"

class conductivity : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString feedWaterC READ feedWaterC WRITE setFeedWaterC NOTIFY feedWaterCChanged)
    Q_PROPERTY(QString reverseOsmC READ reverseOsmC WRITE setReverseOsmC NOTIFY reverseOsmCChanged)
    Q_PROPERTY(QString type_IIC READ type_IIC  WRITE setType_IIC  NOTIFY type_IICChanged)
    Q_PROPERTY(QString tankC READ tankC WRITE setTankC NOTIFY tankChanged)
    Q_PROPERTY(QString type_IC READ type_IC WRITE setType_IC NOTIFY type_ICChanged)

    Q_PROPERTY(QString feedWaterT READ feedWaterT WRITE setFeedWaterT NOTIFY feedWaterTChanged)
    Q_PROPERTY(QString reverseOsmT READ reverseOsmT WRITE setReverseOsmT NOTIFY reverseOsmTChanged)
    Q_PROPERTY(QString type_IIT READ type_IIT  WRITE setType_IIT  NOTIFY type_IITChanged)
    Q_PROPERTY(QString tankT READ tankT WRITE setTankT NOTIFY tankThanged)
    Q_PROPERTY(QString type_IT READ type_IT WRITE setType_IT NOTIFY type_ITChanged)

    Q_PROPERTY(QString feedWaterU READ feedWaterU WRITE setFeedWaterU NOTIFY feedWaterUChanged)
    Q_PROPERTY(QString reverseOsmU READ reverseOsmU WRITE setReverseOsmU NOTIFY reverseOsmUChanged)
    Q_PROPERTY(QString type_IIU READ type_IIU  WRITE setType_IIU  NOTIFY type_IIUChanged)
    Q_PROPERTY(QString tankU READ tankU WRITE setTankU NOTIFY tankUhanged)
    Q_PROPERTY(QString type_IU READ type_IU WRITE setType_IU NOTIFY type_IUChanged)

    Q_PROPERTY(QString tempComp READ tempComp WRITE setTempComp NOTIFY tempCompChanged)

public:
    typedef std::function<void(QString)> f_resistivity_t;
    typedef std::function<void(QString)> f_temperature_t;
    typedef std::map<unsigned int, f_resistivity_t> cell_ID_resistivity_map_t;
    typedef std::map<unsigned int, f_temperature_t> cell_ID_temperature_map_t;

    explicit conductivity(QObject *parent = nullptr);
    ~conductivity();

    void io_event_handler(IOSysControl::IO_EVENT event, std::string info);

    const QString &feedWaterC() const;
    void setFeedWaterC(QString newFeedWaterC);
    const QString &reverseOsmC() const;
    void setReverseOsmC(QString newReverseOsmC);
    const QString &type_IIC() const;
    void setType_IIC(QString newType_IIC);
    const QString &tankC() const;
    void setTankC(QString newTankC);
    const QString &type_IC() const;
    void setType_IC(QString newType_IC);

    const QString &feedWaterT() const;
    void setFeedWaterT(const QString &newFeedWaterT);
    const QString &reverseOsmT() const;
    void setReverseOsmT(const QString &newReverseOsmT);
    const QString &type_IIT() const;
    void setType_IIT(const QString &newType_IIT);
    const QString &tankT() const;
    void setTankT(const QString &newTankT);
    const QString &type_IT() const;
    void setType_IT(const QString &newType_IT);

    const QString &feedWaterU() const;
    Q_INVOKABLE void setFeedWaterU(const QString &newFeedWaterU);
    const QString &reverseOsmU() const;
    Q_INVOKABLE void setReverseOsmU(const QString &newReverseOsmU);
    const QString &type_IIU() const;
    Q_INVOKABLE void setType_IIU(const QString &newType_IIU);
    const QString &tankU() const;
    Q_INVOKABLE void setTankU(const QString &newTankU);
    const QString &type_IU() const;
    Q_INVOKABLE void setType_IU(const QString &newType_IU);

    const QString &tempComp() const;
    void setTempComp(const QString &newTemp_comp);

    void start_reporting() {report_=true;}
    void stop_reporting(){report_=false;}

    void init();

private:
    void prepare_report_function_map();

    QString get_MegaOhms(const QString &val);
    QString get_MicroS(const QString &val);


signals:
    void feedWaterCChanged();
    void reverseOsmCChanged();
    void type_IICChanged();
    void tankChanged();
    void type_ICChanged();

    void feedWaterTChanged();
    void reverseOsmTChanged();
    void type_IITChanged();
    void tankThanged();
    void type_ITChanged();

    void feedWaterUChanged();
    void reverseOsmUChanged();
    void type_IIUChanged();
    void tankUhanged();
    void type_IUChanged();

    void tempCompChanged();

public slots:
    void temperature_comp_on();
    void temperature_comp_off();

private:
    cell_ID_resistivity_map_t show_resistivity_;
    cell_ID_temperature_map_t show_temperature_;

    QString m_feedWaterC, m_raw_feedWaterC;
    QString m_reverseOsmC, m_raw_reverseOsmC;
    QString m_type_IIC, m_raw_type_IIC;
    QString m_tankC, m_raw_tankC;
    QString m_type_IC, m_raw_type_IC;

    QString m_feedWaterT;
    QString m_reverseOsmT;
    QString m_type_IIT;
    QString m_tankT;
    QString m_type_IT;

    QString m_feedWaterU;
    QString m_reverseOsmU;
    QString m_type_IIU;
    QString m_tankU;
    QString m_type_IU;

    QString m_tem_comp;
    bool report_=false; // to control display update

};


#endif // CONDUCTIVITY_H
