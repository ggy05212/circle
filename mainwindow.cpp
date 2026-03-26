#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{


    // 1. 主窗口也设置透明背景
    this->setAttribute(Qt::WA_TranslucentBackground);
//    this->setWindowFlags(Qt::FramelessWindowHint); // 可选：无边框更好看
    this->setStyleSheet("");

    // 2. 中心部件
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setAttribute(Qt::WA_TranslucentBackground);
    this->setCentralWidget(centralWidget);

    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    // 3. QML 控件
    QQuickWidget *m_quickWidget = new QQuickWidget(this);
    m_quickWidget->setSource(QUrl("qrc:/RingProgress.qml"));

    // 4. 核心透明设置
    m_quickWidget->setAttribute(Qt::WA_TranslucentBackground);
    m_quickWidget->setClearColor(Qt::transparent);
    m_quickWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);

    layout->addWidget(m_quickWidget);
    layout->setAlignment(m_quickWidget, Qt::AlignCenter);

    this->resize(500, 500);
}

MainWindow::~MainWindow()
{
//    delete ui;
}


