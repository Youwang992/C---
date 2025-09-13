#ifndef CLIENT_H
#define CLIENT_H

#include "protocol.h"
#include "reshandler.h"

#include <QMainWindow>
#include <QFile>
#include <QDebug>
#include <QTcpSocket>
#include <QDebug>
#include <cstring>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui { class Client; }
QT_END_NAMESPACE

class Client : public QMainWindow
{
    Q_OBJECT

public:

    ~Client();
    void loadConfig();
    QString m_strIP;
    qint16 m_usPort;
    QTcpSocket socket;
    static Client& getInstance();
    void recvMsg();
    QString m_strLoginName;
    void sendMsg(PDU*pdu);
    PDU* readMsg();
    void handleMsg(PDU*pdu);
    ResHandler* rh;
    QString m_strRootPath;
    QByteArray buffer;
public slots:
    void showCnonect();

private slots:
    void on_regist_PB_clicked();

    void on_login_PB_clicked();

private:
    Ui::Client *ui;
    Client(QWidget *parent = nullptr);
    Client(const Client& instance)=delete;
    Client & operator=(const Client&)=delete;
};
#endif // CLIENT_H
