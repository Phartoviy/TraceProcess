#include "processmanager.h"
#include <QStringList>
#include <QLineSeries>
#include <QDebug>


int ProcessManager::startProcess(std::string exec, std::string params){
    processRunning.start(QString::fromStdString(exec),QStringList() << QString::fromStdString(params));
    processRunning.waitForStarted();
    m_pid = processRunning.processId();
    return 0;
}

ProcessInfoM ProcessManager::updateSeriesProcess(){
    QProcess process;
    QStringList arguments;
    arguments << "-p" << QString::number(m_pid)
              << "-o" << "%cpu,%mem,cmd,start,time,pid,ppid,user,stat,vsz,rss";
    process.start("ps",arguments);
    process.waitForFinished();
    QString output = process.readAllStandardOutput();
    QStringList outLines = output.split('\n',Qt::SkipEmptyParts);
    if (outLines.size() >= 2){
        QString line = outLines[1];
        QStringList info = line.split(' ',Qt::SkipEmptyParts);
        if (info.size() >= 11){
            ProcessInfoM containerInfo;
            containerInfo.cpuFullProcess =  info[0].toFloat();
            containerInfo.memFullProcess =  info[1].toFloat();
            containerInfo.timeStartProcess =info[3].toStdString();
            containerInfo.timeCPUProcess =  info[4].toStdString();
            containerInfo.pidProcess =      info[5].toStdString();
            containerInfo.ownerProcess =    info[7].toStdString();
            containerInfo.statProcess =     info[8].toStdString();
            containerInfo.virtMem =         info[9].toFloat();
            containerInfo.RezMem =          info[10].toFloat();
            return containerInfo;
        }
    }
    return ProcessInfoM();
}
