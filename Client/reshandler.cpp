#include "client.h"
#include "index.h"
#include "reshandler.h"

#include <qmessagebox.h>


ResHandler::ResHandler()
{

}

void ResHandler::regist()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"regist ret"<<ret;
    if (ret) {
         QMessageBox::information(&Client::getInstance(), "提示", "注册成功");
    } else {
        QMessageBox::warning(&Client::getInstance(), "提示", "注册失败");
    }

}

void ResHandler::login()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"login ret"<<ret;
    if (ret) {
         Index::getInstance().show();
         Client::getInstance().hide();
         Index::getInstance().setWindowTitle(QString("首页-%1").arg(Client::getInstance().m_strLoginName));
    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "登录失败");
    }
}

void ResHandler::findUser()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData+32,32);
    int ret;
    memcpy(&ret, pdu->caData, sizeof(int));
    qDebug()<<"finduser ret"<<ret;
    if (ret==2) {
         QMessageBox::information(&Index::getInstance(), "提示", "该用户不存在");
        }
    else if(ret==-1){
        QMessageBox::information(&Index::getInstance(), "提示", "查询失败");
        }
    else if(ret==0){
        QMessageBox::information(&Index::getInstance(), "提示", "该用户不在线");
        }
    else if(ret==1){
        int ret=QMessageBox::information(&Index::getInstance(), "提示", "该用户在线","添加好友","取消");
        if(ret==0){
            QString strCurName=Client::getInstance().m_strLoginName;
            QString strTarName=caName;
            PDU * pdu=mkPDU();
            pdu->uiType=ENUM_TYPE_ADD_FRIEND_REQUEST;
            memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
            memcpy(pdu->caData+32,strTarName.toStdString().c_str(),32);
            Client::getInstance().sendMsg(pdu);
        }

        }
    else QMessageBox::warning(&Index::getInstance(), "提示", "执行出错");
}

void ResHandler::onlineUser()
{
    int iSize =pdu->uiMsgLen/32;
    QStringList res;
    char caName[32];
    for(int i=0;i<iSize;i++){
        memcpy(caName,pdu->caMsg+i*32,32);
        if(caName==Client::getInstance().m_strLoginName)continue;
        res.append(caName);
    }
    Index::getInstance().getFriend()->m_pOnlineUser->updateUserList(res);
}

void ResHandler::addFriend()
{
    int ret;
    memcpy(&ret, pdu->caData, sizeof(int));
    qDebug()<<"finduser ret"<<ret;
    if (ret==2) {
         QMessageBox::information(&Index::getInstance(), "提示", "该用户已经是好友");
        }
    else if(ret==-1){
        QMessageBox::information(&Index::getInstance(), "提示", "查询失败");
        }
    else if(ret==0){
        QMessageBox::information(&Index::getInstance(), "提示", "该用户不在线");
        }
    else if(ret==1){
        QMessageBox::information(&Index::getInstance(), "提示", "好友请求已发送");
        }
    else QMessageBox::warning(&Index::getInstance(), "提示", "执行出错");
}

void ResHandler::addFriendResend()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    int ret =QMessageBox::question(&Index::getInstance(),"提示",QString("是否同意 %1 的好友请求").arg(caName));
    if(ret!=QMessageBox::Yes)return;
    PDU*respdu =mkPDU();
    respdu->uiType=ENUM_TYPE_ADD_FRIEND_AGREE_REQUEST;
    memcpy(respdu->caData,pdu->caData,64);
    Client::getInstance().sendMsg(respdu);

}

void ResHandler::addFriendAgree()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"login ret"<<ret;
    if (ret) {
         //QMessageBox::warning(&Index::getInstance(), "提示", "添加好友成功");
         Index::getInstance().getFriend()->flushFriend();
    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "添加好友失败");
    }
}

void ResHandler::flushFriend()
{
    int iSize = pdu->uiMsgLen/32;
    QStringList res;
    char caName[32] = {'\0'};
    for (int i=0; i<iSize; i++) {
        memcpy(caName, pdu->caMsg+i*32, 32);
        res.append(caName);
    }
    Index::getInstance().getFriend()->updateFriendList(res);

}

void ResHandler::delFriend()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"login ret"<<ret;
    if (ret) {
         QMessageBox::warning(&Index::getInstance(), "提示", "删除好友成功");
         Index::getInstance().getFriend()->flushFriend();
    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "删除好友失败");
    }
}

void ResHandler::chat()
{
    Chat* c=Index::getInstance().getFriend()->m_pChat;
    if(c->isHidden())c->show();
    char caChatName[32]={'\0'};
    memcpy(caChatName,pdu->caData,32);
    c->m_strChatName=caChatName;
    c->setWindowTitle(caChatName);
    c->addShow_TE(QString("%1对你说 : %2").arg(caChatName).arg(pdu->caMsg));

}

void ResHandler::mkdir()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"login ret"<<ret;
    if (ret) {
         QMessageBox::warning(&Index::getInstance(), "提示", "创建文件夹成功");
         Index::getInstance().getFile()->flushFile();
    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "创建文件夹失败");
    }
}

void ResHandler::flushFile()
{
    int iCount = pdu->uiMsgLen/sizeof(FileInfo);
    qDebug() << "iCount" << iCount;
    QList<FileInfo*> pFileList;
    for(int i=0; i<iCount; i++) {
        FileInfo* pFileInfo = new FileInfo;
        memcpy(pFileInfo, pdu->caMsg+i*sizeof(FileInfo), sizeof(FileInfo));
        pFileList.append(pFileInfo);
    }
    Index::getInstance().getFile()->updateFileList(pFileList);

}

void ResHandler::moveFile()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"login ret"<<ret;
    if (ret) {
         //QMessageBox::warning(&Index::getInstance(), "提示", "移动文件成功");
         Index::getInstance().getFile()->flushFile();
    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "移动文件失败");
    }
}

void ResHandler::uploadFile()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"uploadFile ret"<<ret;
    if (ret) {
         Index::getInstance().getFile()->uploadFile();
    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "服务器上传文件初始化失败");
    }
}

void ResHandler::uploadFileData()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"load Data ret"<<ret;
    if (ret) {
         QMessageBox::warning(&Index::getInstance(), "提示", "上传文件成功");

    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "上传文件失败");
    }
    Index::getInstance().getFile()->flushFile();
}

void ResHandler::delFile()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"delete file ret"<<ret;
    if (ret) {
         QMessageBox::warning(&Index::getInstance(), "提示", "删除文件成功");

    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "删除文件失败");
    }
    Index::getInstance().getFile()->flushFile();
}

void ResHandler::shareFile()
{
    QMessageBox::warning(&Index::getInstance(), "提示", "分享文件成功");
}

void ResHandler::shareFileRequest()
{
    QString strSharePath = QString(pdu->caMsg);
    int index = strSharePath.lastIndexOf('/');
    QString strFileName = strSharePath.right(strSharePath.size()-index-1);

    QString strMsg = QString("%1 分享文件：%2\n是否接收?").arg(pdu->caData).arg(strFileName);
    int ret = QMessageBox::question(&Index::getInstance(), "分享文件", strMsg);
    if (ret != QMessageBox::Yes) {
        return;
    }
    //caData存当前用户名，caMsg存分享文件的路径
    PDU* respdu = mkPDU(pdu->uiMsgLen);
    respdu->uiType = ENUM_TYPE_SHARE_FILE_AGREE_REQUEST;
    QString strName = Client::getInstance().m_strLoginName;
    memcpy(respdu->caData, strName.toStdString().c_str(), 32);
    memcpy(respdu->caMsg, pdu->caMsg, pdu->uiMsgLen);
    Client::getInstance().sendMsg(respdu);

}

void ResHandler::shareFileAgree()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"recv file ret"<<ret;
    if (ret) {
         QMessageBox::warning(&Index::getInstance(), "提示", "接收文件成功");

    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "接收文件失败");
    }
    Index::getInstance().getFile()->flushFile();
}

void ResHandler::copyFile()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"recv file ret"<<ret;
    if (ret) {
         QMessageBox::warning(&Index::getInstance(), "提示", "复制文件成功");

    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "复制文件失败");
    }
    Index::getInstance().getFile()->flushFile();
}

void ResHandler::renameFile()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    qDebug()<<"rename file ret"<<ret;
    if (ret) {
         QMessageBox::warning(&Index::getInstance(), "提示", "重命名成功");

    } else {
        QMessageBox::warning(&Index::getInstance(), "提示", "重命名失败");
    }
    Index::getInstance().getFile()->flushFile();
}

void ResHandler::downloadFile()
{
    Index::getInstance().getFile()->downFile(pdu);
}

void ResHandler::downloadFileData()
{
    Index::getInstance().getFile()->downFileData(pdu);
}
