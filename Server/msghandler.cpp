#include "msghandler.h"
#include "operatedb.h"
#include "mytcpserver.h"
#include "server.h"
#include "downloader.h"

#include <QDir>

MsgHandler::MsgHandler()
{

}

void MsgHandler::setSocket(MyTcpSocket *socket)
{
    this->socket=socket;
}

PDU *MsgHandler::regist()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    bool ret =OperateDb::getInstance().handleRegist(caName,caPwd);
    qDebug()<<ret;
    if(ret){
      QDir dir;
      bool mkret=dir.mkdir(QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(caName));
      qDebug()<<"mkret:"<<mkret;
    }
    PDU* respdu =mkPDU();
    respdu->uiType=ENUM_TYPE_REGIST_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    //通过socket->write将respdu发送回客户端，使客户端能够接收到注册操作的结果，
    //从而知道注册是否成功。this是tcpsocket
    return respdu;
}

PDU *MsgHandler::login(QString &m_strLoginName)
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    bool ret =OperateDb::getInstance().handleLogin(caName,caPwd);
    qDebug()<<ret;
    if(ret){
        m_strLoginName=caName;
    }
    PDU *respdu =mkPDU();
    respdu->uiType=ENUM_TYPE_LOGIN_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    return respdu;

}

PDU *MsgHandler::findUser()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    int ret =OperateDb::getInstance().handeFindUser(caName);
    qDebug()<<ret;
    PDU*respdu =mkPDU();
    respdu->uiType=ENUM_TYPE_FIND_USER_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    memcpy(respdu->caData+32,caName,32);
    return respdu;

}

PDU *MsgHandler::onlineUser()
{
    QStringList res =OperateDb::getInstance().handeOnlineUser();
    qDebug()<<res.size();
    PDU*respdu =mkPDU(res.size()*32);
    for(int i=0;i<res.size();i++){
        memcpy(respdu->caMsg+i*32,res[i].toStdString().c_str(),32);
    }
    respdu->uiType=ENUM_TYPE_ONLINE_USER_RESPOND;
    memcpy(respdu->caData,&res,sizeof(bool));

    return respdu;
}

PDU *MsgHandler::addFriend()
{
    char caCurName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    int ret=OperateDb::getInstance().handlADDFriend(caCurName,caTarName);
    qDebug()<<"add ret"<<ret;
    if(ret==1){
        MyTcpServer::getInstance().resend(caTarName,pdu);
    }
    PDU*respdu =mkPDU();
    respdu->uiType=ENUM_TYPE_ADD_FRIEND_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(int));
    return respdu;
}

PDU *MsgHandler::addFriendAgree()
{
    char caCurName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    bool ret=OperateDb::getInstance().handlADDFriendAgree(caCurName,caTarName);
    qDebug()<<"agree ret"<<ret;
    PDU*respdu =mkPDU();
    respdu->uiType=ENUM_TYPE_ADD_FRIEND_AGREE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    MyTcpServer::getInstance().resend(caCurName,respdu);
    return respdu;
}

PDU *MsgHandler::flushFriend()
{
    char caCurName[32] = {'\0'};
    memcpy(caCurName, pdu->caData, 32);
    QStringList res = OperateDb::getInstance().handleOnlineFriend(caCurName);
    qDebug() << "flushFriend res.size" << res.size();
    PDU* respdu = mkPDU(res.size()*32);
    for (int i=0; i<res.size(); i++) {
        memcpy(respdu->caMsg+i*32, res[i].toStdString().c_str(), 32);
    }
    respdu->uiType = ENUM_TYPE_FLUSH_FRIEND_RESPOND;
    return respdu;

}

PDU *MsgHandler::delFriend()
{
    char caCurName[32] = {'\0'};
    memcpy(caCurName, pdu->caData, 32);
    char caTarName[32] = {'\0'};
    memcpy(caTarName, pdu->caData+32, 32);
    bool ret = OperateDb::getInstance().handleDelFriend(caCurName, caTarName);
    qDebug() << "delFriend ret" << ret;
    PDU* respdu = mkPDU();
    memcpy(respdu->caData, &ret, sizeof(ret));
    respdu->uiType = ENUM_TYPE_DEL_FRIEND_RESPOND;
    return respdu;

}

PDU *MsgHandler::chat()
{
    qDebug()<<"服务器开始转发";
    char caTarName[32] = {'\0'};
    memcpy(caTarName, pdu->caData+32, 32);
    MyTcpServer::getInstance().resend(caTarName,pdu);
    return NULL;
}

PDU *MsgHandler::mkdir()
{
    QDir dir;
    bool ret;
    QString strPath=QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData);
    if(dir.exists(strPath)){
        ret=0;
        qDebug()<<"文件目录已经存在";
    }
     ret=dir.mkdir(strPath);
    qDebug()<<"pdth:"<<strPath;
    PDU* respdu = mkPDU();
    memcpy(respdu->caData, &ret, sizeof(ret));
    respdu->uiType = ENUM_TYPE_MKDIR_RESPOND;
    return respdu;
}

PDU *MsgHandler::flushFile()
{
    qDebug() << "flushFile path" << pdu->caMsg;
    QDir dir(pdu->caMsg);
    QFileInfoList fileInfoList = dir.entryInfoList();
    int iFileCount = fileInfoList.size();
    PDU* respdu = mkPDU((iFileCount-2)*sizeof(FileInfo));
    respdu->uiType = ENUM_TYPE_FLUSH_FILE_RESPOND;
    for (int i=0,j=0; i<iFileCount; i++) {
        if(fileInfoList[i].fileName()=="."||fileInfoList[i].fileName()==".."){
            continue;
        }
        FileInfo* pFileInfo = (FileInfo*)respdu->caMsg+j++;
        memcpy(pFileInfo->caName, fileInfoList[i].fileName().toStdString().c_str(), 32);
        if (fileInfoList[i].isDir()) {
            pFileInfo->iType = 0;
        } else {
            pFileInfo->iType = 1;
        }
        qDebug() << "pFileInfo->caName" << pFileInfo->caName;
    }
    return respdu;

}

PDU *MsgHandler::moveFile()
{
    int srcLen = 0;
    int tarLen = 0;
    memcpy(&srcLen, pdu->caData, sizeof(int));
    memcpy(&tarLen, pdu->caData+sizeof(int), sizeof(int));

    char* pSrcPath = new char[srcLen+1];
    char* pTarPath = new char[tarLen+1];
    memset(pSrcPath, '\0', srcLen+1);
    memset(pTarPath, '\0', srcLen+1);
    memcpy(pSrcPath, pdu->caMsg, srcLen);
    memcpy(pTarPath, pdu->caMsg+srcLen, tarLen);
    qDebug() << "pSrcPath:" << pSrcPath
             << "pDestPath:" << pTarPath;

    PDU* respdu = mkPDU(0);
    respdu->uiType = ENUM_TYPE_MOVE_FILE_RESPOND;
    bool ret = QFile::rename(pSrcPath, pTarPath);
    memcpy(respdu->caData, &ret, sizeof(bool));
    delete[] pSrcPath;
    delete[] pTarPath;
    pSrcPath = NULL;
    pTarPath = NULL;
    return respdu;

}

PDU *MsgHandler::uploadFile()
{
    m_iReceiveSize = 0;
    char caFileName[32] = {'\0'};
    memcpy(caFileName, pdu->caData, 32);
    memcpy(&m_iUploadFileSize, pdu->caData+32, sizeof(qint64));
    QString strPath = QString("%1/%2").arg(pdu->caMsg).arg(caFileName);
    m_fUploadFile.setFileName(strPath);
    bool ret = m_fUploadFile.open(QIODevice::WriteOnly);
    PDU* respdu = mkPDU();
    memcpy(respdu->caData, &ret, sizeof(ret));
    respdu->uiType = ENUM_TYPE_UPLOAD_FILE_RESPOND;
    return respdu;

}

PDU *MsgHandler::uploadFileData()
{
    m_fUploadFile.write(pdu->caMsg, pdu->uiMsgLen);
    m_iReceiveSize += pdu->uiMsgLen;
    if (m_iReceiveSize < m_iUploadFileSize) {
        return NULL;
    }
    m_fUploadFile.close();
    PDU* respdu = mkPDU();
    respdu->uiType = ENUM_TYPE_UPLOAD_FILE_DATA_RESPOND;
    bool ret = m_iReceiveSize == m_iUploadFileSize;
    memcpy(respdu->caData, &ret, sizeof(ret));
    return respdu;

}

PDU *MsgHandler::delFile()
{
    int delPathLen = 0;
    memcpy(&delPathLen, pdu->caData, sizeof(int));
    char* pDelPath = new char[delPathLen + 1]; // +1用于存储字符串结束符'\0'
    memset(pDelPath, '\0', delPathLen + 1);
    memcpy(pDelPath, pdu->caMsg, delPathLen);
    qDebug() << "待删除路径：" << pDelPath;
    bool ret = false;
    QFileInfo fileInfo(pDelPath);
    if (fileInfo.isFile()) { // 是文件，用QFile删除
        ret = QFile::remove(pDelPath);
    } else if (fileInfo.isDir()) { // 是目录，用QDir删除（仅删除空目录）
        QDir dir(pDelPath);
        ret = dir.removeRecursively(); // 递归删除非空目录（谨慎使用）
    }

    PDU* respdu = mkPDU(0);
    respdu->uiType = ENUM_TYPE_DELETE_FILE_RESPOND;
    memcpy(respdu->caData, &ret, sizeof(bool));
    delete[] pDelPath;
    pDelPath = nullptr;

    return respdu;
}

PDU *MsgHandler::shareFile()
{
    qDebug() << "shareFile start";
    char strCurName[32] = {'\0'};
    int friend_num = 0;
    memcpy(strCurName, pdu->caData, 32);
    memcpy(&friend_num, pdu->caData+32, sizeof(int));
    int size = friend_num*32;
    //转发的pdu存发送者名字和文件路径
    PDU* resendpdu = mkPDU(pdu->uiMsgLen-size);//减去接收者名字的空间，只留路径
    resendpdu->uiType = pdu->uiType;
    memcpy(resendpdu->caData, strCurName, 32);
    memcpy(resendpdu->caMsg, pdu->caMsg+size, pdu->uiMsgLen-size);//pdu中路径在接收者名字后面
    qDebug() << "shareFile friend_num " << friend_num;
    //转发给每个接收者
    char caRecvName[32] = {'\0'};
    for(int i=0; i<friend_num; i++) {
        memcpy(caRecvName, pdu->caMsg+i*32, 32);
        qDebug() << "caRecvName" << caRecvName;
        MyTcpServer::getInstance().resend(caRecvName, resendpdu);
    }
    MemoryPool::deallocate(resendpdu, resendpdu->uiTotalLen);
    resendpdu = NULL;
    PDU* respdu = mkPDU(0);
    respdu->uiType = ENUM_TYPE_SHARE_FILE_RESPOND;
    return respdu;

}

PDU *MsgHandler::shareFileAgree()
{
    QString strRecvPath = QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(pdu->caData);
    QString strShareFilePath = pdu->caMsg;
    int index = strShareFilePath.lastIndexOf('/');
    QString strFileName = strShareFilePath.right(strShareFilePath.size()-index-1);
    strRecvPath = strRecvPath + '/' + strFileName;
    QFileInfo fileInfo(strShareFilePath);
    qDebug() << "strShareFilePath" << strShareFilePath
             << "strRecvPath" << strRecvPath;
    bool ret = true;
    if (fileInfo.isFile()) {
        ret = QFile::copy(strShareFilePath, strRecvPath);
        qDebug() << "shareFileAgree ret: " << ret;
    } else if (fileInfo.isDir()) {
        ret = copyDir(strShareFilePath, strRecvPath);
    }
    PDU* respdu = mkPDU(0);
    memcpy(respdu->caData, &ret, sizeof(bool));
    respdu->uiType = ENUM_TYPE_SHARE_FILE_AGREE_RESPOND;
    return respdu;

}

bool MsgHandler::copyDir(QString strSrcDir, QString strDestDir)
{
    QDir dir;
    dir.mkdir(strDestDir);
    dir.setPath(strSrcDir);
    QFileInfoList fileInfoList = dir.entryInfoList();
    bool ret = true;
    QString srcTmp;
    QString destTmp;
    for (int i=0; i<fileInfoList.size(); i++) {
        if (fileInfoList[i].isFile()) {
            srcTmp = strSrcDir + '/' + fileInfoList[i].fileName();
            destTmp = strDestDir + '/' + fileInfoList[i].fileName();
            if (!QFile::copy(srcTmp, destTmp)) {
                ret = false;
            }
        } else if (fileInfoList[i].isDir()) {
            if (fileInfoList[i].fileName() == QString(".") ||
                    fileInfoList[i].fileName() == QString("..")) {
                continue;
            }
            srcTmp = strSrcDir + '/' + fileInfoList[i].fileName();
            destTmp = strDestDir + '/' + fileInfoList[i].fileName();
            if (!copyDir(srcTmp, destTmp)) {
                 ret = false;
            }
        }
    }
    return ret;

}

PDU *MsgHandler::copyFile()
{
    int srcLen = 0;
    int tarLen = 0;
    memcpy(&srcLen, pdu->caData, sizeof(int));
    memcpy(&tarLen, pdu->caData+sizeof(int), sizeof(int));

    char* pSrcPath = new char[srcLen+1];
    char* pTarPath = new char[tarLen+1];
    memset(pSrcPath, '\0', srcLen+1);
    memset(pTarPath, '\0', srcLen+1);
    memcpy(pSrcPath, pdu->caMsg, srcLen);
    memcpy(pTarPath, pdu->caMsg+srcLen, tarLen);
    QString strTarPath = QString(pTarPath);
    QString strSrcFilePath =QString(pSrcPath) ;
    QFileInfo fileInfo(strSrcFilePath);
    qDebug() << "strSrcFilePath" << strSrcFilePath
             << "strTarPath" << strTarPath;
    bool ret = true;
    if (fileInfo.isFile()) {
        ret = QFile::copy(strSrcFilePath, strTarPath);
        qDebug() << "copyFile ret: " << ret;
    } else if (fileInfo.isDir()) {
        ret = copyDir(strSrcFilePath, strTarPath);
    }
    PDU* respdu = mkPDU(0);
    memcpy(respdu->caData, &ret, sizeof(bool));
    respdu->uiType = ENUM_TYPE_COPY_FILE_RESPOND;
    return respdu;
}

PDU *MsgHandler::renameFile()
{
    qDebug() << "rename start: ";
    char newName[32]={'\0'};
    memcpy(newName,pdu->caData,32);
    char oldName[32]={'\0'};
    memcpy(oldName,pdu->caData+32,32);
    QString strOldPath=pdu->caMsg;
    QString strPath=strOldPath+'/'+oldName;
    QFile file(strPath);
    qDebug() << "old path: " << strOldPath;
    qDebug() << "file path: " << strPath;
    qDebug() << "newName: " << newName;
    bool ret=file.rename(strOldPath+'/'+newName);
    qDebug() << "renameFile ret: " << ret;
    PDU* respdu = mkPDU(0);
    memcpy(respdu->caData, &ret, sizeof(bool));
    respdu->uiType = ENUM_TYPE_RENAME_FILE_RESPOND;
    return respdu;
}

PDU *MsgHandler::downloadFile()
{
    int srcLen = 0;
    memcpy(&srcLen, pdu->caData, sizeof(int));
    char* pSrcPath = new char[srcLen+1];
    memset(pSrcPath, '\0', srcLen+1);
    memcpy(pSrcPath, pdu->caMsg, srcLen);
    m_strDownloadFilePath =QString(pSrcPath) ;
    qDebug() << "m_strDownloadFilePath" << m_strDownloadFilePath;
    QFile file(m_strDownloadFilePath);
    QFileInfo fileInfo(m_strDownloadFilePath);
    qint64 iFileSize = file.size();
    bool isFile=fileInfo.isFile();
    PDU* respdu = mkPDU();
    respdu->uiType = ENUM_TYPE_DOWN_FILE_RESPOND;
    memcpy(respdu->caData, &iFileSize, sizeof(qint64));
    memcpy(respdu->caData+32,&isFile,sizeof (bool));
    return respdu;
}

PDU* MsgHandler::downloadFileData()
{
    qDebug()<<"开始下载";
    Downloader* downloader = new Downloader(m_strDownloadFilePath);
    QObject::connect(downloader, &Downloader::uploadPDU, socket, &MyTcpSocket::sendMsg);
    downloader->start();
    return NULL;
}
