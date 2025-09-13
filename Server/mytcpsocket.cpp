#include "downloader.h"
#include "mytcpsocket.h"
#include "operatedb.h"
#include "protocol.h"
#include<mytcpserver.h>
MyTcpSocket::MyTcpSocket()
{

    mh=new MsgHandler;
    mh->setSocket(this);
}

MyTcpSocket::~MyTcpSocket()
{
    delete mh;
}

void MyTcpSocket::sendMsg(PDU *respdu)
{
    if(respdu==NULL)return;
    this->write((char*)respdu,respdu->uiTotalLen);

    //日志打印
    qDebug()<<"respdu->uiTotalLen"<<respdu->uiTotalLen
            <<"respdu->uiMsgLen"<<respdu->uiMsgLen
            <<"respdu->uiType"<<respdu->uiType
            <<"respdu->caDate"<<respdu->caData
            <<"respdu->caDate+32"<<respdu->caData+32
            <<"respdu->caMsg"<<respdu->caMsg;

    MemoryPool::deallocate(respdu, respdu->uiTotalLen);
    respdu=NULL;
}

PDU *MyTcpSocket::readMsg()
{
    qDebug()<<"yes";
    qDebug()<<this->bytesAvailable();
    uint uiTotalLen=0;
    //读取消息总长度，存到uiTotalLen
    this->read((char*)&uiTotalLen,sizeof(uint));
    //获取消息实际内容长度
    uint uiMsgLen=uiTotalLen-sizeof (PDU);
    //获取消息实际内容长度初始化PDU
    PDU* pdu=mkPDU(uiMsgLen);
    //继续读取剩下的数据到pdu(长度信息单独读取完毕了)
    this->read((char*)pdu+sizeof(uint),uiTotalLen-sizeof(uint));
    //日志打印
    qDebug()<<"pdu->uiTotalLen"<<pdu->uiTotalLen
            <<"pdu->uiMsgLen"<<pdu->uiMsgLen
            <<"pdu->uiType"<<pdu->uiType
            <<"pdu->caDate"<<pdu->caData
            <<"pdu->caDate+32"<<pdu->caData+32
            <<"pdu->caMsg"<<pdu->caMsg;
    return pdu;
}

PDU *MyTcpSocket::handelMsg(PDU *pdu)
{
    if(pdu==NULL)return NULL;
    PDU* respdu =mkPDU();
    mh->pdu=pdu;
    switch (pdu->uiType) {
    case ENUM_TYPE_REGIST_REQUEST:{
        respdu=mh->regist();
        break;
        }
    case ENUM_TYPE_LOGIN_REQUEST:{
       respdu=mh->login(m_strLoginName);
       break;
    }
    case ENUM_TYPE_FIND_USER_REQUEST:{
       respdu=mh->findUser();
       break;
    }
    case ENUM_TYPE_ONLINE_USER_REQUEST:{
       respdu=mh->onlineUser();
       break;
    }
    case ENUM_TYPE_ADD_FRIEND_REQUEST:{
       respdu=mh->addFriend();
       break;
    }
    case ENUM_TYPE_ADD_FRIEND_AGREE_REQUEST:{
       respdu=mh->addFriendAgree();
       break;
    }
    case ENUM_TYPE_FLUSH_FRIEND_REQUEST:{
       respdu=mh->flushFriend();
       break;
    }
    case ENUM_TYPE_DEL_FRIEND_REQUEST:{
      respdu=mh->delFriend();
      break;
    }
    case ENUM_TYPE_CHAT_REQUEST:{
    qDebug()<<"聊天信息接收";
      respdu=mh->chat();
      break;
    }
    case ENUM_TYPE_MKDIR_REQUEST:{
      respdu=mh->mkdir();
      break;
    }
    case ENUM_TYPE_FLUSH_FILE_REQUEST:{
      respdu=mh->flushFile();
      break;
    }
    case ENUM_TYPE_MOVE_FILE_REQUEST:{
      respdu=mh->moveFile();
      break;
    }
    case ENUM_TYPE_UPLOAD_FILE_REQUEST:{
      respdu=mh->uploadFile();
      break;
    }
    case ENUM_TYPE_UPLOAD_FILE_DATA_REQUEST:{
      respdu=mh->uploadFileData();
      break;
    }
    case ENUM_TYPE_DELETE_FILE_REQUEST:{
      respdu=mh->delFile();
      break;
    }
    case ENUM_TYPE_SHARE_FILE_REQUEST:{
      respdu=mh->shareFile();
      break;
    }
    case ENUM_TYPE_SHARE_FILE_AGREE_REQUEST:{
      respdu=mh->shareFileAgree();
      break;
    }
    case ENUM_TYPE_COPY_FILE_REQUEST:{
      respdu=mh->copyFile();
      break;
    }
    case ENUM_TYPE_RENAME_FILE_REQUEST:{
      respdu=mh->renameFile();
      break;
    }
    case ENUM_TYPE_DOWN_FILE_REQUEST:{
      respdu=mh->downloadFile();
      break;
    }
    case ENUM_TYPE_DOWN_FILE_DATA_RESPOND:{
      respdu=mh->downloadFileData();
      break;
    }
        default :break;
    }  
    //free(pdu);
    //pdu=NULL;
    return respdu;
}



void MyTcpSocket::recvMsg()
{
    //定义buffer成员变量，全部未处理的数据
    qDebug() << "recvMsg 接收消息长度" << this->bytesAvailable();
    QByteArray data = this->readAll();
    buffer.append(data);
    while (buffer.size() >= int(sizeof(PDU))) {
        PDU* pdu = (PDU*)buffer.data();
        if (buffer.size() < int(pdu->uiTotalLen)) {
            break;
        }
        PDU* respdu = handelMsg(pdu);
        sendMsg(respdu);
        buffer.remove(0, pdu->uiTotalLen);

    }
}

void MyTcpSocket::clientOffline()
{
    OperateDb::getInstance().handOffline(m_strLoginName.toStdString().c_str());
    MyTcpServer::getInstance().deleteSocket(this);
}
