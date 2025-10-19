#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QHostAddress>
#include <QByteArray>
#include <QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Client-Server Demo");
    resize(700, 300);

    udpSocket = new QUdpSocket(this);
    udpSocket->bind(QHostAddress::LocalHost, port);
    connect(udpSocket, &QUdpSocket::readyRead, this, &MainWindow::receiveMessage);

    // ======= Client Layout =======
    QLabel *clientTitle = new QLabel("Client", this);
    clientTitle->setStyleSheet("color: #00ffff; font-weight:bold; font-size:16px;");
    messageEdit = new QLineEdit(this);
    messageEdit->setPlaceholderText("Type your message here...");
    messageEdit->setStyleSheet("background-color: #1c1c1c; color: #00ffff; padding:5px; font-size:14px;");
    sendButton = new QPushButton("Send", this);
    sendButton->setStyleSheet("background-color: #007acc; color: white; font-weight:bold; padding:5px; font-size:14px;");

    QVBoxLayout *clientLayout = new QVBoxLayout();
    clientLayout->addWidget(clientTitle);
    clientLayout->addSpacing(10);
    clientLayout->addWidget(messageEdit);
    clientLayout->addWidget(sendButton);
    clientLayout->addStretch();
    connect(sendButton, &QPushButton::clicked, this, &MainWindow::sendMessage);

    // ======= Server Layout =======
    QLabel *serverTitle = new QLabel("Server", this);
    serverTitle->setStyleSheet("color: #00ffff; font-weight:bold; font-size:16px;");
    serverLabel = new QLabel("Waiting for message...", this);
    serverLabel->setStyleSheet("color: #d3d3d3; background-color: #2b2b2b; padding:10px; border:1px solid #555; font-size:14px;");
    serverLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    QVBoxLayout *serverLayout = new QVBoxLayout();
    serverLayout->addWidget(serverTitle);
    serverLayout->addSpacing(10);
    serverLayout->addWidget(serverLabel);
    serverLayout->addStretch();

    // ======= Separator =======
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::VLine);
    line->setFrameShadow(QFrame::Sunken);
    line->setStyleSheet("color: #555;");

    // ======= Main Layout =======
    QHBoxLayout *mainLayout = new QHBoxLayout();
    mainLayout->addLayout(clientLayout, 1);
    mainLayout->addWidget(line);
    mainLayout->addLayout(serverLayout, 1);

    QWidget *central = new QWidget(this);
    central->setLayout(mainLayout);
    central->setStyleSheet("background-color: #1c1c1c;"); // پس زمینه مشکی
    setCentralWidget(central);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::sendMessage()
{
    QString message = messageEdit->text();
    if (message.isEmpty()) return;

    QByteArray data = message.toUtf8();
    udpSocket->writeDatagram(data, QHostAddress::LocalHost, port);
    messageEdit->clear();
}

void MainWindow::receiveMessage()
{
    while (udpSocket->hasPendingDatagrams()) {
        QByteArray buffer;
        buffer.resize(udpSocket->pendingDatagramSize());
        udpSocket->readDatagram(buffer.data(), buffer.size());
        QString message = QString::fromUtf8(buffer);
        serverLabel->setText("Server received: " + message);
    }
}
