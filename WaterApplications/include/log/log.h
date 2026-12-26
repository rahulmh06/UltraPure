#ifndef __LOG_H__
#define __LOG_H__

#include <sstream>
#include <string>
#include <stdio.h>
#include <QDateTime>

inline std::string NowTime();

enum class TLogLevel {logERROR,
                      logWARNING,
                      logINFO,
                      logRX,
                      logPrnRX,
                      logSerRX,
                      logTX,
                      logPrnTX,
                      logSerTX,
                      logPHARMACODE,
                      logBARCODE,
                      logDATAMATRIX,
                      logLIQUIDLEVEL,
                      logOCV,
                      logBYPASS,
                      logPRESENCE,
                      logDEBUG,
                      logDEBUG1,
                      logDEBUG2,
                      logDEBUG3,
                      logDEBUG4};

template <typename T>
class Log
{
public:
    Log();
    virtual ~Log();
    std::ostringstream& Get(TLogLevel level = TLogLevel::logINFO);
public:
    static TLogLevel& ReportingLevel();
    static std::string ToString(TLogLevel level);
    static TLogLevel FromString(const std::string& level);
protected:
    std::ostringstream os;
private:
    Log(const Log&);
    Log& operator =(const Log&);
};

template <typename T>
Log<T>::Log()
{
}

template <typename T>
std::ostringstream& Log<T>::Get(TLogLevel level)
{
    os << "- " << NowTime();
    os << " " << ToString(level) << ": ";
    int add_tab=0;
    if (level == TLogLevel::logDEBUG4)
        add_tab=5;
    else if (level == TLogLevel::logDEBUG3)
        add_tab=5;
    else if (level == TLogLevel::logDEBUG2)
        add_tab=5;
    else if (level == TLogLevel::logDEBUG1)
        add_tab=5;
    else if (level == TLogLevel::logDEBUG)
        add_tab=5;
    else if (level == TLogLevel::logINFO)
        add_tab=4;
    else if (level == TLogLevel::logWARNING)
        add_tab=3;
    else if (level == TLogLevel::logERROR)
        add_tab=2;
    else if ((level == TLogLevel::logRX)||(level == TLogLevel::logPrnRX)||(level == TLogLevel::logSerRX))
        add_tab=1;
    else if ((level == TLogLevel::logTX)||(level == TLogLevel::logPrnTX)||(level == TLogLevel::logSerTX))
        add_tab=0;
    else if (level == TLogLevel::logPHARMACODE)
        add_tab=0;
    else if (level == TLogLevel::logBARCODE)
        add_tab=0;
    else if (level == TLogLevel::logDATAMATRIX)
        add_tab=0;
    else if (level == TLogLevel::logOCV)
        add_tab=0;
    else if (level == TLogLevel::logBYPASS)
        add_tab=0;
    else if (level == TLogLevel::logPRESENCE)
        add_tab=0;
    else if (level == TLogLevel::logLIQUIDLEVEL)
        add_tab=0;

    os << std::string(add_tab,'\t');
    return os;
}

template <typename T>
Log<T>::~Log()
{
    os << std::endl;
    T::Output(os.str());
}

template <typename T>
TLogLevel& Log<T>::ReportingLevel()
{
    static TLogLevel reportingLevel = TLogLevel::logDEBUG4;
    return reportingLevel;
}

template <typename T>
std::string Log<T>::ToString(TLogLevel level)
{
    if (level == TLogLevel::logDEBUG4)
        return "DEBUG4";
    else if (level == TLogLevel::logDEBUG3)
        return "DEBUG3";
    else if (level == TLogLevel::logDEBUG2)
        return "DEBUG2";
    else if (level == TLogLevel::logDEBUG1)
        return "DEBUG1";
    else if (level == TLogLevel::logTX)
        return "TX";
    else if (level == TLogLevel::logPrnTX)
        return "PrnTX";
    else if (level == TLogLevel::logSerTX)
        return "SerTX";
    else if (level == TLogLevel::logRX)
        return "RX";
    else if (level == TLogLevel::logPrnRX)
        return "PrnRX";
    else if (level == TLogLevel::logSerRX)
        return "SerRX";
    else if (level == TLogLevel::logDEBUG)
        return "DEBUG";
    else if (level == TLogLevel::logINFO)
        return "INFO";
    else if (level == TLogLevel::logWARNING)
        return "WARNING";
    else if (level == TLogLevel::logERROR)
        return "ERROR";
    else if (level == TLogLevel::logPHARMACODE)
        return "PHM";
    else if (level == TLogLevel::logBARCODE)
        return "BAR";
    else if (level == TLogLevel::logDATAMATRIX)
        return "DAT";
    else if (level == TLogLevel::logOCV)
        return "OCV";
    else if (level == TLogLevel::logBYPASS)
        return "BYP";
    else if (level == TLogLevel::logPRESENCE)
        return "PRNS";
    else if (level == TLogLevel::logLIQUIDLEVEL)
        return "LVL";
    else
        return "UNDEFINED";
}

template <typename T>
TLogLevel Log<T>::FromString(const std::string& level)
{
    if (level == "DEBUG4")
        return TLogLevel::logDEBUG4;
    if (level == "DEBUG3")
        return TLogLevel::logDEBUG3;
    if (level == "DEBUG2")
        return TLogLevel::logDEBUG2;
    if (level == "DEBUG1")
        return TLogLevel::logDEBUG1;
    if (level == "TX")
        return TLogLevel::logTX;
    if (level == "PrnTX")
        return TLogLevel::logPrnTX;
    if (level == "SerTX")
        return TLogLevel::logSerTX;
    if (level == "RX")
        return TLogLevel::logRX;
    if (level == "PrnRX")
        return TLogLevel::logPrnRX;
    if (level == "SerRX")
        return TLogLevel::logSerRX;
    if (level == "PHM")
        return TLogLevel::logPHARMACODE;
    if (level == "BAR")
        return TLogLevel::logBARCODE;
    if (level == "DAT")
        return TLogLevel::logDATAMATRIX;
    if (level == "OCV")
        return TLogLevel::logOCV;
    if (level == "BYP")
        return TLogLevel::logBYPASS;
    if (level == "PRNS")
        return TLogLevel::logPRESENCE;
    if (level == "LVL")
        return TLogLevel::logLIQUIDLEVEL;
    if (level == "DEBUG")
        return TLogLevel::logDEBUG;
    if (level == "INFO")
        return TLogLevel::logINFO;
    if (level == "WARNING")
        return TLogLevel::logWARNING;
    if (level == "ERROR")
        return TLogLevel::logERROR;
    Log<T>().Get(TLogLevel::logWARNING) << "Unknown logging level '" << level << "'. Using INFO level as default.";
    return TLogLevel::logINFO;
}

class Output2FILE
{
public:
    static FILE*& Stream();
    static void Output(const std::string& msg);
};

inline FILE*& Output2FILE::Stream()
{
    static FILE* pStream = stderr;
    return pStream;
}

inline void Output2FILE::Output(const std::string& msg)
{   
    FILE* pStream = Stream();
    if (!pStream)
        return;
    fprintf(pStream, "%s", msg.c_str());
    fflush(pStream);
}

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#   if defined (BUILDING_FILELOG_DLL)
#       define FILELOG_DECLSPEC   __declspec (dllexport)
#   elif defined (USING_FILELOG_DLL)
#       define FILELOG_DECLSPEC   __declspec (dllimport)
#   else
#       define FILELOG_DECLSPEC
#   endif // BUILDING_DBSIMPLE_DLL
#else
#   define FILELOG_DECLSPEC
#endif // _WIN32

class FILELOG_DECLSPEC FILELog : public Log<Output2FILE> {};

#ifndef FILELOG_MAX_LEVEL
#define FILELOG_MAX_LEVEL TLogLevel::logDEBUG4
#endif

#define FILE_LOG(level) \
    if (level > FILELOG_MAX_LEVEL) ;\
    else if (level > FILELog::ReportingLevel() || !Output2FILE::Stream()) ; \
    else FILELog().Get(level)

inline std::string NowTime()
{
    QDateTime dateTime = dateTime.currentDateTime();
    std::string date_time = dateTime.toString("yyyy-MM-dd HH.mm.ss.zzz").toStdString();
    //QDateTime dateTime = QDateTime(QDateTime(),"dd-MMM-yy hh.mm.ss.zzz000000 A")
    return date_time;
}

#endif //__LOG_H__
