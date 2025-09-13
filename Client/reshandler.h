#ifndef RESHANDLER_H
#define RESHANDLER_H

#include "protocol.h"

#include <qobject.h>



class ResHandler: public QObject
{
public:
    ResHandler();
    PDU *pdu;
    void regist();
    void login();
    void findUser();
    void onlineUser();
    void addFriend();
    void addFriendResend();
    void addFriendAgree();
    void flushFriend();
    void delFriend();
    void chat();
    void mkdir();
    void flushFile();
    void moveFile();
    void uploadFile();
    void uploadFileData();
    void delFile();
    void shareFile();
    void shareFileRequest();
    void shareFileAgree();
    void copyFile();
    void renameFile();
    void downloadFile();
    void downloadFileData();
};

#endif // RESHANDLER_H
