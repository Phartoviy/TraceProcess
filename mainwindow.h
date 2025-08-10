#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "manager/processmanager.h"
#include <QMainWindow>
#include <QHBoxLayout>
#include <QLineSeries>
#include <QAreaSeries>
#include <QChartView>
#include <QPieSeries>
#include <QChart>
#include <QAction>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

using namespace QtCharts;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_ChooseProgramm_clicked();

    void on_RunProgramm_clicked();

    void on_update_graph_info();

    void on_actCommon_triggered(bool checked);

    void on_actCPU_triggered(bool checked);

    void on_actMEM_triggered(bool checked);

    void on_actPIE_triggered(bool checked);

private:
    Ui::MainWindow *ui;
    QWidget        *m_widget;
    QVBoxLayout    *m_layout;
    QTimer         *m_timer;

    QChartView     *m_chartView;
    QChart         *m_chartExpenseMemory;
    QChart         *m_chartLoadMemory;
    QChart         *m_chartLoadProcessor;
    QChart         *m_chartTimeProcessor;

    std::string    m_fileExec{""};
    ProcessManager m_manager;
    ModeGraph      m_modeApp{ModeGraph::Common};
    int            m_totalSec{0};

    QtCharts::QLineSeries *m_virtualMemeorySerial;
    QtCharts::QLineSeries *m_rezidentalMemeorySerial;
    QtCharts::QLineSeries *m_cpuFULLSerial;
    QtCharts::QLineSeries *m_memFULLSerial;
    QtCharts::QPieSeries  *m_pieSerial;
    QtCharts::QLineSeries *m_baseLine;
    float                 m_maxValue{1};
    int                   countSeconds(std::string timeStr);
};
#endif // MAINWINDOW_H
