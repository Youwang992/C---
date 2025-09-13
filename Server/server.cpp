#include "server.h"
#include "ui_server.h"
#include "mytcpserver.h"
#include <qfile.h>

Server::Server(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Server)
{
    ui->setupUi(this);
    loadconfig();
    MyTcpServer::getInstance().listen(QHostAddress(m_strIP),m_usPort);
}

Server &Server::getInstance()
{
    static Server instance;
    return  instance;
}

Server::~Server()
{
    delete ui;
}

void Server::loadconfig()
{
    QFile file(":/client.config");
    if(file.open(QIODevice::ReadOnly)) {
        QString strData = QString(file.readAll());
        qDebug() << "strData" << strData;
        QStringList strList = strData.split("\r\n");
        m_strIP = strList[0];
        m_usPort = strList[1].toUShort(); //quint6
        m_strRootPath=strList[2];
        qDebug() << "ip" << m_strIP << "port" << m_usPort<<"RootPath"<<m_strRootPath;

        file.close();
    } else {
        qDebug() << "打开文件失败";
    }
}

