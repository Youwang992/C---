#include "client.h"
#include "index.h"
#include "protocol.h"
#include "ui_client.h"
#include <QHostAddress>

Client::Client(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Client)
{
    ui->setupUi(this);
    loadConfig();
    rh=new ResHandler;
    connect(&socket,&QTcpSocket::connected,this,&Client::Client::showCnonect);
    connect(&socket, &QTcpSocket::readyRead, this, &Client::recvMsg);
        // 添加：连接"有数据可读"信号到recvMsg函数（关键缺失部分）
    socket.connectToHost(QHostAddress(m_strIP), m_usPort);
}

Client::~Client()
{
    delete ui;
    delete rh;
}


void Client::loadConfig()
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

Client &Client::getInstance()
{
    static Client instance;
    return instance;
}

void Client::recvMsg()
{

    //定义buffer成员变量，全部未处理的数据
    QByteArray data = socket.readAll();
    buffer.append(data);
    while (buffer.size() >= int(sizeof(PDU))) {
        PDU* pdu = (PDU*)buffer.data();
        if (buffer.size() < int(pdu->uiTotalLen)) {
            break;
        }
        handleMsg(pdu);
        buffer.remove(0, pdu->uiTotalLen);

    }
}

void Client::sendMsg(PDU *pdu)
{
    socket.write((char*)pdu,pdu->uiTotalLen);
    //日志打印
    qDebug()<<"pdu->uiTotalLen"<<pdu->uiTotalLen
            <<"pdu->uiMsgLen"<<pdu->uiMsgLen
            <<"pdu->uiType"<<pdu->uiType
            <<"pdu->caDate"<<pdu->caData
            <<"pdu->caDate+32"<<pdu->caData+32
            <<"pdu->caMsg"<<pdu->caMsg;

}

PDU* Client::readMsg()
{
    qDebug() << "recvMsg 接收消息长度" << socket.bytesAvailable();
        uint uiTotalLen = 0;
        socket.read((char*)&uiTotalLen, sizeof(uint));
        uint uiMsgLen = uiTotalLen - sizeof(PDU);
        PDU* pdu = mkPDU(uiMsgLen);
        socket.read((char*)pdu+sizeof(uint), uiTotalLen-sizeof(uint));
        qDebug() << "recvMsg pdu->uiPDULen" << pdu->uiTotalLen
                 << "pdu->uiMsgLen" << pdu->uiMsgLen
                 << "pdu->uiType" << pdu->uiType
                 << "pdu->caData" << pdu->caData
                 << "pdu->caData+32" << pdu->caData+32
                 << "pdu->caMsg" << pdu->caMsg;
        return pdu;
}

void Client::handleMsg(PDU *pdu)
{
    rh->pdu=pdu;
    switch (pdu->uiType) {
    case ENUM_TYPE_REGIST_RESPOND: {
        rh->regist();
        break;
    }
    case ENUM_TYPE_LOGIN_RESPOND: {
        rh->login();
        break;
    }
    case ENUM_TYPE_FIND_USER_RESPOND: {
        rh->findUser();
        break;
        }
    case ENUM_TYPE_ONLINE_USER_RESPOND: {
        rh->onlineUser();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_RESPOND: {
        rh->addFriend();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_REQUEST: {
        rh->addFriendResend();
        break;
    }
    case ENUM_TYPE_ADD_FRIEND_AGREE_RESPOND: {
        rh->addFriendAgree();
        break;
    }
    case ENUM_TYPE_FLUSH_FRIEND_RESPOND:{
        rh->flushFriend();
        break;
    }
    case ENUM_TYPE_DEL_FRIEND_RESPOND:{
        rh->delFriend();
        break;
    }
    case ENUM_TYPE_CHAT_REQUEST:{
        rh->chat();
        break;
    }
    case ENUM_TYPE_MKDIR_RESPOND:{
        rh->mkdir();
        break;
    }
    case ENUM_TYPE_FLUSH_FILE_RESPOND:{
        rh->flushFile();
        break;
    }
    case ENUM_TYPE_MOVE_FILE_RESPOND:{
        rh->moveFile();
        break;
    }
    case ENUM_TYPE_UPLOAD_FILE_RESPOND:{
        rh->uploadFile();
        break;
    }
    case ENUM_TYPE_UPLOAD_FILE_DATA_RESPOND:{
        rh->uploadFileData();
        break;
    }
    case ENUM_TYPE_DELETE_FILE_RESPOND:{
        rh->delFile();
        break;
    }
    case ENUM_TYPE_SHARE_FILE_RESPOND:{
        rh->shareFile();
        break;
    }
    case ENUM_TYPE_SHARE_FILE_REQUEST:{
        rh->shareFileRequest();
        break;
    }
    case ENUM_TYPE_SHARE_FILE_AGREE_RESPOND:{
        rh->shareFileAgree();
        break;
    }
    case ENUM_TYPE_COPY_FILE_RESPOND:{
        rh->copyFile();
        break;
    }
    case ENUM_TYPE_RENAME_FILE_RESPOND:{
        rh->renameFile();
        break;
    }
    case ENUM_TYPE_DOWN_FILE_RESPOND:{
        rh->downloadFile();
        break;
    }
    case ENUM_TYPE_DOWN_FILE_DATA_RESPOND:{
        rh->downloadFileData();
        break;
    }
    default:
        break;
    }
    //释放内存
    //free(pdu);
    //pdu=NULL;
}

void Client::showCnonect()
{
    qDebug()<<"连接成功";
}


void Client::on_regist_PB_clicked()
{
    QString strName =ui->name_LE->text();
    QString strPwd =ui->pwd_LE->text();
    if(strName.toStdString().size()==0||strName.toStdString().size()>32||strPwd.toStdString().size()==0||strPwd.toStdString().size()>32){
      QMessageBox::information(this,"提示","用户名或密码长度非法");
      return;
    }
    PDU* pdu=mkPDU();
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strPwd.toStdString().c_str(),32);
    pdu->uiType = ENUM_TYPE_REGIST_REQUEST;
    sendMsg(pdu);
}

void Client::on_login_PB_clicked()
{
    QString strName =ui->name_LE->text();
    QString strPwd =ui->pwd_LE->text();
    if(strName.toStdString().size()==0||strName.toStdString().size()>32||strPwd.toStdString().size()==0||strPwd.toStdString().size()>32){
      QMessageBox::information(this,"提示","用户名或密码长度非法");
      return;
    }
    m_strLoginName= strName;
    PDU* pdu=mkPDU();
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strPwd.toStdString().c_str(),32);
    pdu->uiType = ENUM_TYPE_LOGIN_REQUEST;
    sendMsg(pdu);
}
