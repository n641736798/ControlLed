#include "mainwindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    // 创建界面
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);
    QPushButton *btn_on = new QPushButton("开灯", this);
    QPushButton *btn_off = new QPushButton("关灯", this);
    
    // 设置按钮大小
    btn_on->setMinimumHeight(60);
    btn_off->setMinimumHeight(60);
    
    layout->addWidget(btn_on);
    layout->addWidget(btn_off);
    layout->setSpacing(20);
    layout->setContentsMargins(40, 40, 40, 40);
    
    setCentralWidget(centralWidget);
    setWindowTitle("LED控制器");
    resize(300, 250);
    
    // 连接信号与槽
    connect(btn_on, &QPushButton::clicked, this, &MainWindow::on_btn_on_clicked);
    connect(btn_off, &QPushButton::clicked, this, &MainWindow::on_btn_off_clicked);
    
    // 初始化串口
    serial = new QSerialPort(this);
    // 列出所有可用串口，用于手动选择
    QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();
    if (!ports.isEmpty()) {
        // 注意：这里的端口名需要根据你的电脑实际情况修改
        serial->setPortName("COM3"); // 假设是 COM3
        serial->setBaudRate(QSerialPort::Baud115200);
        serial->setDataBits(QSerialPort::Data8);
        serial->setParity(QSerialPort::NoParity);
        serial->setStopBits(QSerialPort::OneStop);
        serial->setFlowControl(QSerialPort::NoFlowControl);
        if (!serial->open(QIODevice::ReadWrite)) {
            QMessageBox::critical(this, "错误", "无法打开串口！\n请检查串口是否被占用或端口号是否正确。");
        }
    } else {
        QMessageBox::warning(this, "警告", "没有找到可用串口！\n请检查USB转TTL模块是否正确连接。");
    }
}

MainWindow::~MainWindow()
{
    if (serial->isOpen())
        serial->close();
}

void MainWindow::on_btn_on_clicked()
{
    if (serial->isOpen()) {
        serial->write("1");
    } else {
        QMessageBox::warning(this, "提示", "串口未打开，请先检查串口连接！");
    }
}

void MainWindow::on_btn_off_clicked()
{
    if (serial->isOpen()) {
        serial->write("0");
    } else {
        QMessageBox::warning(this, "提示", "串口未打开，请先检查串口连接！");
    }
}
