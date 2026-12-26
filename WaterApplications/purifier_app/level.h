#ifndef LEVEL_H
#define LEVEL_H

#include <QObject>
#include "../include/SDIO/iosyscontrol.h"

class level : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString levelPercent READ levelPercent WRITE setLevelPercent NOTIFY levelPercentChanged)
    Q_PROPERTY(QString levelVolume READ levelVolume WRITE setLevelVolume NOTIFY levelVolumeChanged)
    Q_PROPERTY(QString levelRaw READ levelRaw WRITE setLevelRaw NOTIFY levelRawChanged)

    // [LVL_EMPTY]=2425; 	// calibration count 0% //0
    // [LVL_FULL]=13878;	// calibration count 100% //100
    Q_PROPERTY(QString levelEmpty READ levelEmpty WRITE setLevelEmpty NOTIFY levelEmptyChanged)
    Q_PROPERTY(QString levelFull READ levelFull WRITE setLevelFull NOTIFY levelFullChanged)

    // [LVL_START]=800;  // start production % * 10 empty
    // [LVL_MAX]=900; 	// stop production % * 10  full
    // [LVL_MIN]=100; 	// stop distribution % * 10 dry protect
    Q_PROPERTY(QString levelStart READ levelStart WRITE setLevelStart NOTIFY levelStartChanged)
    Q_PROPERTY(QString levelMax READ levelMax WRITE setLevelMax NOTIFY levelMaxChanged)
    Q_PROPERTY(QString levelMin READ levelMin WRITE setLevelMin NOTIFY levelMinChanged)

    // [TANK_FULL_LTRS] = 500; // liters *10
    Q_PROPERTY(QString levelLiters READ levelLiters WRITE setLevelLiters NOTIFY levelLitersChanged)

    Q_PROPERTY(QString levelOverFlow READ levelOverFlow WRITE setLevelOverFlow NOTIFY levelOverFlowChanged)

public:
    explicit level(QObject *parent = nullptr);
    ~level();

    void io_event_handler(IOSysControl::IO_EVENT event, std::string info);
    void init_ui();

    const QString &levelPercent() const;
    void setLevelPercent(QString newLevelPercent);
    const QString &levelVolume() const;
    void setLevelVolume(QString newLevelVolume);
    const QString &levelRaw() const;
    void setLevelRaw(QString newLevelRaw);

    const QString &levelEmpty() const;
    Q_INVOKABLE void setLevelEmpty(QString newLevelEmpty);
    const QString &levelFull() const;
    Q_INVOKABLE void setLevelFull(QString newLevelFull);

    const QString &levelStart() const;
    Q_INVOKABLE void setLevelStart(QString newLevelStart);
    const QString &levelMax() const;
    Q_INVOKABLE void setLevelMax(QString newLevelMax);
    const QString &levelMin() const;
    Q_INVOKABLE void setLevelMin(QString newLevelMin);

    const QString &levelOverFlow() const;
    Q_INVOKABLE void setLevelOverFlow(QString newLevelOverFlow);

    const QString &levelLiters() const;
    void setLevelLiters(QString newLevelLiters);


private:
    void load_level_calibration();
    void load_level_setpoints();
    void save_level_calibration();
    void save_level_setpoints();


signals:
    void levelPercentChanged();
    void levelVolumeChanged();
    void levelRawChanged();

    void levelEmptyChanged();
    void levelFullChanged();

    void levelStartChanged();
    void levelMaxChanged();
    void levelMinChanged();

    void levelOverFlowChanged();

    void levelLitersChanged();

public slots:
    void saveLvelSettings();

private:
    QString m_levelPercent;
    QString m_levelVolume;
    QString m_levelRaw;

    QString m_levelEmpty;
    QString m_levelFull;

    QString m_levelStart;
    QString m_levelMax;
    QString m_levelMin;

    QString m_levelOverFlow;

    QString m_levelLiters;
};


#endif // LEVEL_H
