#ifndef MSGHANDLER_H
#define MSGHANDLER_H

#include "MyTcpSocket.h"
#include "protocol.h"
#include<QDebug>
#include <qfile.h>
//#include"mytcpsocket.h"
class MyTcpSocket;


class MsgHandler
{
public:  
    MsgHandler();
    PDU*pdu;
    MyTcpSocket * socket;
    void setSocket(MyTcpSocket * socket);
    QFile m_fUploadFile;
    qint64 m_iUploadFileSize;
    qint64 m_iReceiveSize;
    QString m_strDownloadFilePath;
    PDU* regist();
    PDU* login(QString &m_strLoginName);
    PDU* findUser();
    PDU* onlineUser();
    PDU* addFriend();
    PDU* addFriendAgree();
    PDU* flushFriend();
    PDU* delFriend();
    PDU* chat();
    PDU* mkdir();
    PDU* flushFile();
    PDU* moveFile();
    PDU* uploadFile();
    PDU* uploadFileData();
    PDU* delFile();
    PDU* shareFile();
    PDU* shareFileAgree();
    bool copyDir(QString strSrcDir, QString strDestDir);
    PDU* copyFile();
    PDU* renameFile();
    PDU* downloadFile();
    PDU* downloadFileData();
};

#endif // MSGHANDLER_H
