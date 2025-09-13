#include "chat.h"
#include "protocol.h"
#include "ui_chat.h"
#include "client.h"


Chat::Chat(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Chat)
{
    ui->setupUi(this);
}

Chat::~Chat()
{
    delete ui;
}

void Chat::addShow_TE(QString strMsg)
{
    ui->show_TE->append(strMsg);
}

void Chat::on_send_PB_clicked()
{
    qDebug()<<"发送按钮cliecked";
    QString strMsg=ui->msg_LE->text();

    if(strMsg==NULL)return ;
    ui->msg_LE->clear();
    PDU* pdu=mkPDU(strMsg.toStdString().size());
    pdu->uiType=ENUM_TYPE_CHAT_REQUEST;
    memcpy(pdu->caData,Client::getInstance().m_strLoginName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,m_strChatName.toStdString().c_str(),32);
    memcpy(pdu->caMsg,strMsg.toStdString().c_str(),strMsg.toStdString().size());
    Client::getInstance().sendMsg(pdu);

    addShow_TE(QString("你对%1说 : %2").arg(m_strChatName).arg(strMsg));
}
