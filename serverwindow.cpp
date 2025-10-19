#include "ServerWindow.h"
#include <QVBoxLayout>
#include <QHostAddress>

ServerWindow::ServerWindow(QWidget *parent) : QWidget(parent), port(8888) {
    this->setWindowTitle("Server");
    this->resize(400, 200);

    udpSocket = new QUdpSocket(this);
    udpSocket->bind(QHostAddress::LocalHost, port);

    QVBoxLayout *layout = new QVBoxLayout(this);

    receivedMessageLabel = new QLabel("Received message will appear here.", this);
    layout->addWidget(receivedMessageLabel);

    connect(udpSocket, &QUdpSocket::readyRead, this, &ServerWindow::receiveMessage);
}


void ServerWindow::receiveMessage() {
    while (udpSocket->hasPendingDatagrams()) {
        QByteArray buffer;
        buffer.resize(udpSocket->pendingDatagramSize());
        udpSocket->readDatagram(buffer.data(), buffer.size());
        QString message = QString::fromUtf8(buffer);
        receivedMessageLabel->setText("Received message: " + message);
    }
}
