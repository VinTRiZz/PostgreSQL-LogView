#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QMessageBox>
#include <QMenu>
#include <QClipboard>
#include <QFile>
#include <QDate>

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->progressBar->hide();

    m_pLogReader = new LogDataReader(this);

    m_pModel = new LogsDisplayModel(this);
    m_pModel->setReader(m_pLogReader);
    ui->listViewLogs->setModel(m_pModel);

    const auto logfilePath = QString("/var/log/postgresql/postgresql-%1.log").arg(QString::number(QDate::currentDate().day()));
    ui->lineEditLogFile->setText(logfilePath);

    connect(m_pLogReader, &LogDataReader::parsingWarning,
            this, [this](auto warnText){
        QMessageBox::warning(this, "Warning", QString("Parsing encountered error:\n%1\nTo reparse file, press the button").arg(warnText));
    });

    if (!m_pLogReader->init(ui->lineEditLogFile->text())) {
        QMessageBox::critical(this, "Parsing", "Failed to parse file");
        return;
    }

    connect(ui->pushButtonApplyFilter, &QPushButton::clicked,
            this, [this](){
        ui->statusbar->showMessage("Applying filter...");
        qApp->processEvents(QEventLoop::ExcludeUserInputEvents);
        m_pModel->setSearchWord(QString(".*%1.*").arg(ui->lineEditSearchWord->text()));

        uint8_t resLt {0};
        resLt |= (ui->checkBoxLTDebug->isChecked()     ? LT_Debug : 0);
        resLt |= (ui->checkBoxLTNotice->isChecked()    ? LT_Notice : 0);
        resLt |= (ui->checkBoxLTWarning->isChecked()   ? LT_Warning : 0);
        resLt |= (ui->checkBoxLTError->isChecked()     ? LT_Error : 0);
        resLt |= (ui->checkBoxLTContext->isChecked()   ? LT_Decription : 0);
        m_pModel->setDisplayLogtype(resLt);

        ui->statusbar->showMessage("Applying filter complete", 3000);
    });

    connect(ui->pushButtonReparse, &QPushButton::clicked,
            this, [this](){
        m_pLogReader->init(ui->lineEditLogFile->text(), true);
    });

    connect(m_pLogReader, &LogDataReader::parsingProcess_parsingStarted,
            this, [this](){
        ui->statusbar->showMessage("Parsing logs file...");
        ui->progressBar->setValue(0);
        ui->progressBar->show();
    });

    connect(m_pLogReader, &LogDataReader::parsingProcess_parsingStatus,
            this, [this](const auto& msg){
        ui->statusbar->showMessage(QString("Parser: %1").arg(msg));
    });

    connect(m_pLogReader, &LogDataReader::parsingProcess_updatePercent,
            ui->progressBar, &QProgressBar::setValue);

    connect(m_pLogReader, &LogDataReader::parsingProcess_parsingComplete,
            this, [this](){
        ui->progressBar->setValue(100);
        ui->progressBar->hide();
        ui->statusbar->showMessage("Parsing complete");
    });

    connect(ui->pushButtonClearLogfile, &QPushButton::clicked,
            this, [this](){
        QFile srcFile(ui->lineEditLogFile->text());
        if (!srcFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            qDebug() << "Failed to clear logfile. Reason:" << srcFile.errorString();
            return false;
        }
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

