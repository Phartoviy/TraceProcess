#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QTimer>
#include <QTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow){
    ui->setupUi(this);
    m_widget = new QWidget;
    m_layout = new QVBoxLayout();
    m_timer = new QTimer(this);
    m_chartExpenseMemory = new QChart();
    m_chartExpenseMemory->legend()->hide();
    m_chartLoadMemory = new QChart();
    m_chartLoadMemory->legend()->hide();
    m_chartLoadProcessor = new QChart();
    m_chartLoadProcessor->legend()->hide();
    m_chartTimeProcessor = new QChart();
    m_chartTimeProcessor->legend()->hide();
    m_chartView = new QtCharts::QChartView(m_chartExpenseMemory);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    connect(m_timer,&QTimer::timeout,this,&MainWindow::on_update_graph_info);

    m_virtualMemeorySerial = new QLineSeries;
    m_rezidentalMemeorySerial = new QLineSeries;
    m_cpuFULLSerial = new QLineSeries;
    m_memFULLSerial = new QLineSeries;
    m_baseLine      = new QLineSeries;
    m_pieSerial     = new QPieSeries;

    QAreaSeries* area1 = new QAreaSeries(m_virtualMemeorySerial, m_rezidentalMemeorySerial);
    QAreaSeries* area2 = new QAreaSeries(m_rezidentalMemeorySerial, m_baseLine);
    QAreaSeries* area3 = new QAreaSeries(m_cpuFULLSerial, m_baseLine);
    QAreaSeries* area4 = new QAreaSeries(m_memFULLSerial, m_baseLine);
    area1->setBrush(QBrush(QColor(100, 150, 255, 100)));
    area2->setBrush(QBrush(QColor(0, 255, 127)));
    area3->setBrush(QBrush(QColor(100, 150, 255, 100)));
    area4->setBrush(QBrush(QColor(100, 150, 255, 100)));
    area1->setPen(QPen(QBrush(QColor(255, 255, 255)),1));
    area2->setPen(QPen(QBrush(QColor(255, 255, 255)),1));
    area3->setPen(QPen(QBrush(QColor(255, 255, 255)),1));
    area4->setPen(QPen(QBrush(QColor(255, 255, 255)),1));

    m_chartExpenseMemory->addSeries(area1);
    m_chartExpenseMemory->addSeries(area2);
    m_chartLoadMemory->addSeries(area4);
    m_chartLoadProcessor->addSeries(area3);
    m_chartExpenseMemory->createDefaultAxes();
    m_chartLoadMemory->createDefaultAxes();
    m_chartLoadProcessor->createDefaultAxes();

    m_chartExpenseMemory->setTitle("График потребления памяти");
    m_chartLoadMemory->setTitle("График нагрузки на диск");
    m_chartLoadProcessor->setTitle("График нагрузки на процессор");

    m_chartTimeProcessor->addSeries(m_pieSerial);
    m_chartTimeProcessor->createDefaultAxes();
    //m_chartRV->createDefaultAxes();

    m_layout->addWidget(ui->label);
    m_layout->addWidget(ui->horizontalLayoutWidget);
    m_layout->addWidget(ui->label_2);
    m_layout->addWidget(ui->ParamsProgramm);
    m_layout->addWidget(m_chartView);
    m_layout->addWidget(ui->groupBox);
    m_layout->addWidget(ui->horizontalLayoutWidget_2);
    ui->RunProgramm->setEnabled(false);

    ui->actCommon->setChecked(true);

    m_widget->setLayout(m_layout);
    setCentralWidget(m_widget);
    setWindowTitle("Трассировщик процессов в Linux");
    setWindowIcon(QIcon(":/new/logo_trace.png"));
    showMaximized();
}

MainWindow::~MainWindow(){
    delete ui;
}

void MainWindow::on_ChooseProgramm_clicked(){
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Выберите исполняемый файл"),
        tr("Программы;Все файлы (*.*)")
        );
    if (!fileName.isEmpty()) {
        QFileInfo fileInfo(fileName);
        if (!fileInfo.isExecutable()) {
            QMessageBox::critical(this,"Файл не соответствует!","Файл не является исполняемым!");
            ui->lineProgramm->setText(fileName);
            ui->RunProgramm->setEnabled(false);
            m_fileExec.clear();
        }
        else{
            ui->lineProgramm->setText(fileName);
            ui->RunProgramm->setEnabled(true);
            m_fileExec = fileName.toStdString();
        }
    }
}

void MainWindow::on_RunProgramm_clicked(){
    if (m_fileExec.empty()){
        QMessageBox::warning(this, "Ошибка", "Не выбран исполняемый файл!");
        return;
    }
    m_manager.startProcess(m_fileExec,ui->ParamsProgramm->toPlainText().toStdString());
    m_timer->start(500);
}

void MainWindow::on_update_graph_info(){
    auto objectInfo = m_manager.updateSeriesProcess();
    m_virtualMemeorySerial->append(m_totalSec, objectInfo.virtMem/1000);
    m_rezidentalMemeorySerial->append(m_totalSec, objectInfo.RezMem/1000);
    m_cpuFULLSerial->append(m_totalSec, objectInfo.cpuFullProcess);
    m_memFULLSerial->append(m_totalSec, objectInfo.memFullProcess);
    m_baseLine->append(m_totalSec++,0);//установим базовую линию
    ui->virtLabel->setText("Выделенная память: "+QString::number(objectInfo.virtMem/1000)+" Мб");
    ui->rezidLabel->setText("\tИспользованная память: "+QString::number(objectInfo.RezMem/1000)+" Мб");
    ui->PIDLabel->setText("Идентификационный номер: "+QString::fromStdString(objectInfo.pidProcess));
    ui->PER_CPU_LABEL->setText("Нагрузка на процессор: "+QString::number(objectInfo.cpuFullProcess)+"%");
    ui->PER_MEM_LABEL->setText("\tНагрузка на диск: "+QString::number(objectInfo.memFullProcess)+"%");
    ui->USER_LABEL->setText("Пользователь: "+QString::fromStdString(objectInfo.ownerProcess));
    ui->HOT_TIME_CPU_LABEL->setText("\tВремя нагрузки на процессор: "+QString::fromStdString(objectInfo.timeCPUProcess) + " Мин");

    switch(m_modeApp){
    case ModeGraph::Common:
    {
        if (m_maxValue < objectInfo.virtMem/1000){
            m_maxValue = objectInfo.virtMem/1000 * 1.25;
        }

        m_chartExpenseMemory->axes(Qt::Vertical).first()->setRange(0,m_maxValue);
        m_chartExpenseMemory->axes(Qt::Horizontal).first()->setRange(0,m_totalSec*1.25);
        break;
    }
    case ModeGraph::CPU:
    {
        m_chartLoadProcessor->axes(Qt::Vertical).first()->setRange(0,objectInfo.cpuFullProcess*2.5);
        m_chartLoadProcessor->axes(Qt::Horizontal).first()->setRange(0,m_totalSec*1.25);
        break;
    }
    case ModeGraph::MEM:
    {
        m_chartLoadMemory->axes(Qt::Vertical).first()->setRange(0,objectInfo.memFullProcess*2.5);
        m_chartLoadMemory->axes(Qt::Horizontal).first()->setRange(0,m_totalSec*1.25);
        break;
    }
    case ModeGraph::PIE:
    {
        m_pieSerial->clear();
        int loadTime = countSeconds(objectInfo.timeCPUProcess);
        m_pieSerial->append("All time",m_totalSec/2);
        m_pieSerial->append("Load time",loadTime);
        m_chartTimeProcessor->setTitle("Процессорное время "+QString::number(loadTime)+" сек");
        //m_chartTimeProcessor->axes(Qt::Vertical).first()->setRange(0,100);
        //m_chartTimeProcessor->axes(Qt::Horizontal).first()->setRange(0,100);
        break;
    }
    default:
        break;
    }

    if (objectInfo.virtMem == 0 &&
        objectInfo.RezMem == 0){
        QMessageBox::information(this,"Конец трассировки.","Трассировка процесса окончена.");
        m_timer->stop();
    }
}

int MainWindow::countSeconds(std::string timeStr){
    QString tempStr = QString::fromStdString(timeStr);
    QTime time = QTime::fromString(tempStr,"HH:mm:ss");
    int total = time.minute() * 60 + time.second();
    return total;
}

void MainWindow::on_actCommon_triggered(bool checked){
    if (checked){
        m_modeApp = ModeGraph::Common;
        ui->actCPU->setChecked(false);
        ui->actMEM->setChecked(false);
        ui->actPIE->setChecked(false);
        m_chartView->setChart(m_chartExpenseMemory);
    }
}

void MainWindow::on_actCPU_triggered(bool checked){
    if (checked){
        m_modeApp = ModeGraph::CPU;
        ui->actCommon->setChecked(false);
        ui->actMEM->setChecked(false);
        ui->actPIE->setChecked(false);
        m_chartView->setChart(m_chartLoadProcessor);
    }
}



void MainWindow::on_actMEM_triggered(bool checked){
    if (checked){
        m_modeApp = ModeGraph::MEM;
        ui->actCPU->setChecked(false);
        ui->actCommon->setChecked(false);
        ui->actPIE->setChecked(false);
        m_chartView->setChart(m_chartLoadMemory);
    }
}


void MainWindow::on_actPIE_triggered(bool checked){
    if (checked){
        m_modeApp = ModeGraph::PIE;
        ui->actCPU->setChecked(false);
        ui->actMEM->setChecked(false);
        ui->actCommon->setChecked(false);
        m_chartView->setChart(m_chartTimeProcessor);
    }
}

