#include "dashboard.h"

#include <QApplication>
// #include "../include/settingsadapter.h"
// #include "../include/SDIO/iocom.h"

#include <QFile>
#include <QMessageBox>
#include "../include/configuration.h"
#include "../include/log/log.h"

#define TO_STRING(str) # str
#define TO_STRING_(str) TO_STRING(str)

#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    //validate configuration
    bool database_exists = QFile::exists(CFG_FILE);
    if(!database_exists){
        QMessageBox msg(NULL);
        msg.setText("System Configuration not found.\n Run SysConfig.");
        msg.exec();
        return 1;
    }

    try {
        //log file initialization
        std::string log_file_name,fname;
        std::string curr_app_name = TO_STRING_(APP_NAME);
        std::string curr_app_version = TO_STRING_(APP_VERSION);

        QDateTime dateTime = dateTime.currentDateTime();
        log_file_name = dateTime.toString("yyyy-MM-dd HHmmss").toStdString();
        log_file_name += ".log";
        fname = CFG_LOG_PATH + curr_app_name+"_" +log_file_name;
        FILE *pFile = fopen(fname.c_str(), "a");
        Output2FILE::Stream() = pFile;
        FILE_LOG(TLogLevel::logINFO) << "Application \'"<< curr_app_name << "\'( Ver: '" << curr_app_version << "') started.";
        // dashboard w;
        // w.show();
        // FILE_LOG(TLogLevel::logINFO) << "Application closed Successfully.";

    } catch (std::exception&) {
        // Dialog_Message msg(NULL);
        // msg.MessageCritical(QDialog::tr("Failed").toStdString(), e.what());
        // QApplication::quit();
    }
    dashboard w;
    w.show();

    return a.exec();
}
