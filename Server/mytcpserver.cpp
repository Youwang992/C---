#include "clienttask.h"

#include "mytcpserver.h"
#include"mytcpsocket.h"
MyTcpServer &MyTcpServer::getInstance()
{
    static MyTcpServer instance;
    return instance;
}

MyTcpServer::MyTcpServer()
{
    threadPool.setMaxThreadCount(8);
}

void MyTcpServer::incomingConnection(qintptr handle)//客户端描述符
{
    qDebug()<<"新客户端连接成功";
    MyTcpSocket* pTcpSocket = new MyTcpSocket;
    pTcpSocket->setSocketDescriptor(handle);
    m_tcpSocketList.append(pTcpSocket);
    for(int i=0;i<m_tcpSocketList.size();i++){
        qDebug()<<m_tcpSocketList[i];
    }

    ClientTask* task=new ClientTask(pTcpSocket);
    threadPool.start(task);
}

void MyTcpServer::deleteSocket(MyTcpSocket *mysocket)
{
    m_tcpSocketList.removeOne(mysocket);
    mysocket->deleteLater();
    mysocket=NULL;
    for(int i=0;i<m_tcpSocketList.size();i++){
        qDebug()<<m_tcpSocketList.at(i)->m_strLoginName;
    }
}

void MyTcpServer::resend(char* strName, PDU *pdu)
{
    if(strName==NULL||pdu==NULL)return ;
    for(int i=0;i<m_tcpSocketList.size();i++){
        if(QString(strName)==m_tcpSocketList[i]->m_strLoginName){
            m_tcpSocketList[i]->write((char*)pdu,pdu->uiTotalLen);
            qDebug()<<"转发数据信息："
                    <<"ressendpdu->uiTotalLen"<<pdu->uiTotalLen
                    <<"respdu->uiMsgLen"<<pdu->uiMsgLen
                    <<"respdu->uiType"<<pdu->uiType
                    <<"respdu->caDate"<<pdu->caData
                    <<"respdu->caDate+32"<<pdu->caData+32
                    <<"respdu->caMsg"<<pdu->caMsg;
            break;
        }
    }

}
