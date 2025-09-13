#include "client.h"
#include "friend.h"
#include "protocol.h"
#include "ui_friend.h"

#include <QInputDialog>
#include <qmessagebox.h>

Friend::Friend(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Friend)
{
    ui->setupUi(this);
    m_pOnlineUser=new OnlineUser;
    m_pChat=new Chat();
    flushFriend();
}

Friend::~Friend()
{
    delete ui;
    delete m_pOnlineUser;
    delete m_pChat;
}

void Friend::flushFriend()
{
    PDU* pdu = mkPDU();
        pdu->uiType = ENUM_TYPE_FLUSH_FRIEND_REQUEST;
        memcpy(pdu->caData, Client::getInstance().m_strLoginName.toStdString().c_str(), 32);
        Client::getInstance().sendMsg(pdu);

}

void Friend::updateFriendList(QStringList friendList)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(friendList);
    qDebug()<<"列表添加信息成功";

}

QListWidget *Friend::getFriend_LW()
{
    return ui->listWidget;
}

void Friend::on_findUser_PB_clicked()
{

    bool isOk; // 用于判断用户是否点击“确定”
    QString strName = QInputDialog::getText(this, "查找用户", "用户名:", QLineEdit::Normal, "", &isOk);
    if (!isOk) {
        return;
    }
    if(strName.isEmpty()||strName.toStdString().size()>32){
       QMessageBox::information(this,"提示","用户名不合法");
        return ;
    }
    PDU* pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_FIND_USER_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    Client::getInstance().sendMsg(pdu);

}

void Friend::on_onlineUser_PB_clicked()
{
    if(m_pOnlineUser->isHidden()){
        m_pOnlineUser->show();
    }
    PDU* pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_ONLINE_USER_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void Friend::on_flushFriend_PB_clicked()
{
    flushFriend();
}

void Friend::on_delFriend_PB_clicked()
{
    qDebug()<<"删除按钮clicked";
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if (!pItem) {
        return;
    }
    QString strDelName = pItem->text();
    qDebug()<<"删除用户"<<strDelName;
    int ret = QMessageBox::question(this, "提示", QString("是否确认删除好友 %1?").arg(strDelName));
    if (ret != QMessageBox::Yes) {
        return;
    }
    PDU* pdu = mkPDU();
    pdu->uiType = ENUM_TYPE_DEL_FRIEND_REQUEST;
    memcpy(pdu->caData, Client::getInstance().m_strLoginName.toStdString().c_str(), 32);
    memcpy(pdu->caData+32, strDelName.toStdString().c_str(), 32);
    Client::getInstance().sendMsg(pdu);

}

void Friend::on_vhat_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if (!pItem) {
        return;
    }
    if(m_pChat->isHidden()){
        m_pChat->show();
    }
    m_pChat->m_strChatName=pItem->text();
    m_pChat->setWindowTitle(m_pChat->m_strChatName);
}
