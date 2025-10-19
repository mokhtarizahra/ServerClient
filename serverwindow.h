#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QWidget>
#include <QUdpSocket>
#include <QLabel>
#include <QTimer>

class ServerWindow : public QWidget {
    Q_OBJECT

public:
    explicit ServerWindow(QWidget *parent = nullptr);

private slots:
    void receiveMessage();

private:
    QLabel *receivedMessageLabel;
    QUdpSocket *udpSocket;
    int port;
};

#endif // SERVERWINDOW_H
