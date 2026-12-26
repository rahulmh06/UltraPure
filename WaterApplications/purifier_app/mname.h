#ifndef MNAME_H
#define MNAME_H

#include <QObject>
#include <map>
class mname: public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString sysName READ sysName WRITE setSysName NOTIFY sysNameChanged)
    Q_PROPERTY(QString feedWaterSense READ feedWaterSense WRITE setFeedWaterSense NOTIFY feedWaterSenseChanged)
    Q_PROPERTY(QString feedWaterCond READ feedWaterCond WRITE setFeedWaterCond NOTIFY feedWaterCondChanged)
    Q_PROPERTY(QString roWaterCond READ roWaterCond WRITE setRoWaterCond NOTIFY roWaterCondChanged)
    Q_PROPERTY(QString typeIICond READ typeIICond WRITE setTypeIICond NOTIFY typeIICondChanged)
    Q_PROPERTY(QString tankLevel READ tankLevel WRITE setTankLevel NOTIFY tankLevelChanged)
    Q_PROPERTY(QString typeICond READ typeICond WRITE setTypeICond NOTIFY typeICondChanged)
    Q_PROPERTY(QString EDIPresent READ EDIPresent WRITE setEDIPresent NOTIFY EDIPresentChanged)
    Q_PROPERTY(QString UVPresent READ UVPresent WRITE setUVPresent NOTIFY UVPresentChanged)
    Q_PROPERTY(QString volumeDisp READ volumeDisp WRITE setVolumeDisp NOTIFY volumeDispChanged)
    Q_PROPERTY(QString pressureSence READ pressureSence WRITE setPressureSence NOTIFY pressureSenceChanged)
    Q_PROPERTY(QString flowMeter READ flowMeter WRITE setFlowMeter NOTIFY flowMeterChanged)
    Q_PROPERTY(QString ext24V READ ext24V WRITE setExt24V NOTIFY ext24VChanged)
    Q_PROPERTY(QString totalFlowGen READ totalFlowGen WRITE setTotalFlowGen NOTIFY totalFlowGenChanged)
    Q_PROPERTY(QString totalVolume READ totalVolume WRITE setTotalVolume NOTIFY totalVolumeChanged)
    Q_PROPERTY(QString alarmShow READ alarmShow WRITE setAlarmShow NOTIFY alarmShowChanged)
    Q_PROPERTY(QString TOC READ TOC WRITE setTOC NOTIFY TOCChanged)
    Q_PROPERTY(QString tankCond READ tankCond WRITE setTankCond NOTIFY tankCondChanged)

public:
    mname();
    ~mname();
    unsigned int get_nameVal(){return m_nameVal;}

    const QString &sysName() const;
    Q_INVOKABLE void  setSysName(QString newsysName );
    const QString &feedWaterSense() const;
    Q_INVOKABLE void  setFeedWaterSense(QString newfeedWaterSense );
    const QString &feedWaterCond() const;
    Q_INVOKABLE void  setFeedWaterCond(QString newfeedWaterCond );
    const QString &roWaterCond() const;
    Q_INVOKABLE void  setRoWaterCond(QString newroWaterCond );
    const QString &typeIICond() const;
    Q_INVOKABLE void  setTypeIICond(QString newtypeIICond );
    const QString &tankLevel() const;
    Q_INVOKABLE void  setTankLevel(QString newtankLevel );
    const QString &typeICond() const;
    Q_INVOKABLE void  setTypeICond(QString newtypeICond );
    const QString &EDIPresent() const;
    Q_INVOKABLE void  setEDIPresent(QString newEDIPresent );
    const QString &UVPresent() const;
    Q_INVOKABLE void  setUVPresent(QString newUVPresent );
    const QString &volumeDisp() const;
    Q_INVOKABLE void  setVolumeDisp(QString newvolumeDisp );
    const QString &pressureSence() const;
    Q_INVOKABLE void  setPressureSence(QString newpressureSence );
    const QString &flowMeter() const;
    Q_INVOKABLE void  setFlowMeter(QString newflowMeter );
    const QString &ext24V() const;
    Q_INVOKABLE void  setExt24V(QString newext24V );
    const QString &totalFlowGen() const;
    Q_INVOKABLE void  setTotalFlowGen(QString newtotalFlowGen );
    const QString &totalVolume() const;
    Q_INVOKABLE void  setTotalVolume(QString newtotalVolume );
    const QString &alarmShow() const;
    Q_INVOKABLE void  setAlarmShow(QString newalarmShow );
    const QString &TOC() const;
    Q_INVOKABLE void  setTOC(QString newsetTOC );
    const QString &tankCond() const;
    Q_INVOKABLE void  setTankCond(QString newtankCond );

    Q_INVOKABLE void exit();

private:
    void init();
    void savemName(QString mname);
    void laodmName(QString mname);

signals:
    void sysNameChanged();
    void feedWaterSenseChanged();
    void feedWaterCondChanged();
    void roWaterCondChanged();
    void typeIICondChanged();
    void tankLevelChanged();
    void typeICondChanged();
    void EDIPresentChanged();
    void UVPresentChanged();
    void volumeDispChanged();
    void pressureSenceChanged();
    void flowMeterChanged();
    void ext24VChanged();
    void totalFlowGenChanged();
    void totalVolumeChanged();
    void alarmShowChanged();
    void TOCChanged();
    void tankCondChanged();

private:
    QString m_sysName;
    QString m_feedWaterSense;
    QString m_feedWaterCond;
    QString m_roWaterCond;
    QString m_typeIICond;
    QString m_tankLevel;
    QString m_typeICond;
    QString m_EDIPresent;
    QString m_UVPresent;
    QString m_volumeDisp;
    QString m_pressureSence;
    QString m_flowMeter;
    QString m_ext24V;
    QString m_totalFlowGen;
    QString m_totalVolume;
    QString m_alarmShow;
    QString m_TOC;
    QString m_tankCond;

    unsigned int m_nameVal;
    std::map<std::string, unsigned int> mname_map_;
};

#endif // MNAME_H
