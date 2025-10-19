#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QWidget>
#include <QUdpSocket>
#include <QLineEdit>
#include <QPushButton>

class ClientWindow : public QWidget {
    Q_OBJECT

public:
    explicit ClientWindow(QWidget *parent = nullptr);

private slots:
    void sendMessage();

private:
    QLineEdit *messageEdit;
    QPushButton *sendButton;
    QUdpSocket *udpSocket;
    int port;
};

#endif // CLIENTWINDOW_H
