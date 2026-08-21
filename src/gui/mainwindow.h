#pragma once

#include <QMainWindow>

#include "src/utility/logdatareader.h"

#include "logsdisplaymodel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    LogsDisplayModel*   m_pModel {nullptr};
    LogDataReader*      m_pLogReader {nullptr};
};
