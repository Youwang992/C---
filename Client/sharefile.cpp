#include "client.h"
#include "index.h"
#include "sharefile.h"
#include "ui_sharefile.h"

ShareFile::ShareFile(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ShareFile)
{
    ui->setupUi(this);
}

ShareFile::~ShareFile()
{
    delete ui;
}

void ShareFile::updateFriend_LW()
{
    ui->listWidget->clear();
    QListWidget* friendList = Index::getInstance().getFriend()->getFriend_LW();
    for (int i=0; i<friendList->count();i++) {
        QListWidgetItem* pFriendItem = new QListWidgetItem(*friendList->item(i));
        ui->listWidget->addItem(pFriendItem);
    }

}

void ShareFile::on_allSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++){
        ui->listWidget->item(i)->setSelected(true);
    }
}

void ShareFile::on_cancleSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++){
        ui->listWidget->item(i)->setSelected(false);
    }
}

void ShareFile::on_ok_PB_clicked()
{
    QString strCurName = Client::getInstance().m_strLoginName;
    QString strCurPath = Index::getInstance().getFile()->m_strCurPath;
    QString strShareFileName = Index::getInstance().getFile()->m_strShareFileName;
    QString strPath = strCurPath + "/" + strShareFileName;
    QList<QListWidgetItem*> pItems = ui->listWidget->selectedItems();
    int friend_num = pItems.size();
    //选择的好友名和路径放入caMsg，当前用户名和选中的好友数量放入caData
    PDU* pdu = mkPDU(32*pItems.size()+strPath.toStdString().size()+1);
    pdu->uiType = ENUM_TYPE_SHARE_FILE_REQUEST;
    memcpy(pdu->caData, strCurName.toStdString().c_str(), 32);
    memcpy(pdu->caData+32, &friend_num, sizeof(int));

    for (int i=0;i<friend_num;i++) {
        memcpy((char*)(pdu->caMsg)+i*32, pItems.at(i)->text().toStdString().c_str(), 32);
    }
    memcpy((char*)(pdu->caMsg)+friend_num*32, strPath.toStdString().c_str(), strPath.size());
    Client::getInstance().sendMsg(pdu);


}
