#include "ClientWindow.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QHostAddress>

ClientWindow::ClientWindow(QWidget *parent) : QWidget(parent), port(8888) {
    this->setWindowTitle("Client");
    this->resize(400, 200);

    udpSocket = new QUdpSocket(this);

    QVBoxLayout *layout = new QVBoxLayout(this);

    messageEdit = new QLineEdit(this);
    sendButton = new QPushButton("Send", this);

    layout->addWidget(messageEdit);
    layout->addWidget(sendButton);

    connect(sendButton, &QPushButton::clicked, this, &ClientWindow::sendMessage);
}


void ClientWindow::sendMessage() {
    QString message = messageEdit->text();
    QByteArray data = message.toUtf8();
    udpSocket->writeDatagram(data, QHostAddress::LocalHost, port);
    QMessageBox::information(this, "Info", "Message sent!");
}
