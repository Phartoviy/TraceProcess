#ifndef PROCESSMANAGER_H
#define PROCESSMANAGER_H
#include <iostream>
#include <QChart>
#include <QProcess>

enum ModeGraph{
    Common,
    CPU,
    MEM,
    PIE
};

struct ProcessInfoM{
    std::string ownerProcess;
    std::string pidProcess;
    float       cpuFullProcess;
    float       memFullProcess;
    float       virtMem;
    float       RezMem;
    std::string statProcess;
    std::string timeStartProcess;
    std::string timeCPUProcess;
};

class ProcessManager
{
public:
    ProcessManager() = default;
    int startProcess(std::string exec, std::string params);
    ProcessInfoM updateSeriesProcess();
private:
    long m_pid;
    QProcess processRunning;
};

#endif // PROCESSMANAGER_H
