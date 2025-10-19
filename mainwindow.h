#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QUdpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void sendMessage();
    void receiveMessage();

private:
    Ui::MainWindow *ui;

    // Client widgets
    QLineEdit *messageEdit;
    QPushButton *sendButton;

    // Server widgets
    QLabel *serverLabel;

    QUdpSocket *udpSocket;
    int port = 8888;
};
#endif // MAINWINDOW_H
