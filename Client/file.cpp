#include "client.h"
#include "file.h"
#include "index.h"
#include "uploader.h"

#include <QFileDialog>
#include <qinputdialog.h>
#include <qmessagebox.h>
#include <qmessagebox.h>
#include <ui_file.h>

File::File(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::File)
{
    ui->setupUi(this);
    m_strUserPath=QString("%1/%2").arg(Client::getInstance().m_strRootPath).arg(Client::getInstance().m_strLoginName);
    m_strCurPath=m_strUserPath;
    m_pShareFile=new ShareFile();
    flushFile();
}

File::~File()
{
    delete ui;
    delete m_pShareFile;
}

void File::flushFile()
{
    PDU* pdu=mkPDU(m_strCurPath.toStdString().size()+1);
    pdu->uiType=ENUM_TYPE_FLUSH_FILE_REQUEST;
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}

void File::updateFileList(QList<FileInfo *> pFileList)
{
    foreach (FileInfo* pFileInfo, m_pFileList) {
        delete pFileInfo;
    }
    m_pFileList = pFileList;
    ui->listWidget->clear();
    foreach (FileInfo* pFileInfo, pFileList) {
        QListWidgetItem* pItem = new QListWidgetItem;
        if (pFileInfo->iType == 0) {
            pItem->setIcon(QIcon(QPixmap(":/dir.png")));
        } else if (pFileInfo->iType == 1) {
            pItem->setIcon(QIcon(QPixmap(":/file.png")));
        }
        pItem->setText(pFileInfo->caName);
        ui->listWidget->addItem(pItem);
    }

}




void File::on_mkDir_PB_clicked()
{
    bool isOk; // 用于判断用户是否点击“确定”
    QString strNewDir = QInputDialog::getText(this, "提示", "新建文件夹名:", QLineEdit::Normal, "", &isOk);
    if (!isOk) {
        return;
    }
    if(strNewDir.toStdString().size()>32||strNewDir.toStdString().size()==0){
        QMessageBox::information(this,"提示","文件夹名非法");
                return;
    }
    PDU* pdu=mkPDU(m_strCurPath.toStdString().size()+1);
    pdu->uiType=ENUM_TYPE_MKDIR_REQUEST;
    memcpy(pdu->caData,strNewDir.toStdString().c_str(),32);
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}

void File::on_flushFile_PB_clicked()
{
   flushFile();
}



void File::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    foreach(FileInfo* pFileInfo,m_pFileList){
        if(item->text()==pFileInfo->caName&&pFileInfo->iType!=0){
            return;
        }
    }
    m_strCurPath=m_strCurPath+"/"+item->text();
    flushFile();
}

void File::on_return_PB_clicked()
{
    if (m_strCurPath == m_strUserPath) {
        return;
    }
    int index = m_strCurPath.lastIndexOf('/');
    m_strCurPath.remove(index, m_strCurPath.size() - index);
    flushFile();

}

void File::on_mvFile_PB_clicked()
{
    if (ui->mvFile_PB->text() == "移动文件") {
        QListWidgetItem* pItem = ui->listWidget->currentItem();
        if (pItem == NULL) {
            return;
        }
        QMessageBox::information(this, "移动文件", "请选择要移动到的目录");
        //修改按钮上的文字
        ui->mvFile_PB->setText("确认/取消");
        //记录选择的文件名及它的当前路径
        m_strMvName = pItem->text();
        m_strMvPath = m_strCurPath;
        return;
    }

    ui->mvFile_PB->setText("移动文件");
   //如果用户选择了目录就移动到该目录下，如果没有选择目录（没有选择或选的是文件）就移动到当前路径
   QListWidgetItem* pItem = ui->listWidget->currentItem();
   //获取要移动到的目录
   QString strTarPath;
   if (pItem == NULL) {
       strTarPath = m_strCurPath;
   } else {
       strTarPath = m_strCurPath + "/" + pItem->text();
       foreach (FileInfo* pFileInfo, m_pFileList) {
           if (pItem->text() == pFileInfo->caName && pFileInfo->iType !=0) {
               strTarPath = m_strCurPath;
               break;
           }
       }    }
   //询问用户是否确认移动
   QString strShowPath = '~'+strTarPath.right(strTarPath.size()-11)+'/';
   int ret = QMessageBox::information(this, "移动文件", QString("是否确认移动到\n%1？").arg(strShowPath), "确认", "取消");
   if (ret != 0) {
       return;
   }

   //拼接文件的原完整路径和要移动到的完整路径
   strTarPath = strTarPath + "/" + m_strMvName;
   QString strSrcPath = m_strMvPath + "/" + m_strMvName;

   //两个路径放入caMsg，将两个路径的长度分别放入caData，服务器取路径时根据长度取
   int iSrcPathLen = strSrcPath.toStdString().size();
   int iTarPathLen = strTarPath.toStdString().size();
   qDebug() << "iSrcPathLen" << iSrcPathLen << "iTarPathLen" << iTarPathLen;
   PDU* pdu = mkPDU(iSrcPathLen+iTarPathLen+1);
   pdu->uiType = ENUM_TYPE_MOVE_FILE_REQUEST;
   memcpy(pdu->caData, &iSrcPathLen, sizeof(int));
   memcpy(pdu->caData+sizeof(int), &iTarPathLen, sizeof(int));
   memcpy(pdu->caMsg, strSrcPath.toStdString().c_str(), iSrcPathLen);
   memcpy(pdu->caMsg+iSrcPathLen, strTarPath.toStdString().c_str(), iTarPathLen);
   Client::getInstance().sendMsg(pdu);
}





void File::on_delFile_PB_clicked()
{
    QListWidgetItem* pItem=ui->listWidget->currentItem();
    if(pItem==NULL)return ;
    QString strDelPath=m_strCurPath+'/'+pItem->text();
    int ret=QMessageBox::warning(this,"提示","确定要删除这个文件吗？","确定","取消");
    if(ret)return;
    qDebug()<<"开始删除";
    int iDelPathLen = strDelPath.toStdString().size();
    PDU* pdu=mkPDU(iDelPathLen);
    memcpy(pdu->caData,&iDelPathLen,sizeof(int));
    memcpy(pdu->caMsg,strDelPath.toStdString().c_str(),iDelPathLen);
    pdu->uiType=ENUM_TYPE_DELETE_FILE_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void File::uploadError(QString strError)
{
    QMessageBox::warning(this,"提示",strError);
}

void File::on_shareFile_PB_clicked()
{
    Index::getInstance().getFriend()->flushFriend();
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if (pItem == NULL) {
        return;
    }
    m_strShareFileName = pItem->text();
    m_pShareFile->updateFriend_LW();
    if (m_pShareFile->isHidden()) {
        m_pShareFile->show();
    }

}

void File::on_copyFile_PB_clicked()
{
    if (ui->copyFile_PB->text() == "复制文件") {
        QListWidgetItem* pItem = ui->listWidget->currentItem();
        if (pItem == NULL) {
            return;
        }
        QMessageBox::information(this, "复制文件", "请选择要复制到的目录");

        ui->copyFile_PB->setText("确认/取消");

        m_strMvName = pItem->text();
        m_strMvPath = m_strCurPath;
        return;
    }

    ui->copyFile_PB->setText("复制文件");

   QListWidgetItem* pItem = ui->listWidget->currentItem();
   QString strTarPath;
   if (pItem == NULL) {
       strTarPath = m_strCurPath;
   } else {
       strTarPath = m_strCurPath + "/" + pItem->text();
       foreach (FileInfo* pFileInfo, m_pFileList) {
           if (pItem->text() == pFileInfo->caName && pFileInfo->iType !=0) {
               strTarPath = m_strCurPath;
               break;
           }
       }    }
   QString strShowPath = '~'+strTarPath.right(strTarPath.size()-11)+'/';
   int ret = QMessageBox::information(this, "复制文件", QString("是否确认复制到\n%1？").arg(strShowPath), "确认", "取消");
   if (ret != 0) {
       return;
   }
   strTarPath = strTarPath + "/" + m_strMvName;
   QString strSrcPath = m_strMvPath + "/" + m_strMvName;
    if(strTarPath==strSrcPath){
        QMessageBox::warning(&Index::getInstance(), "提示", "不可复制到当前目录");
        return;
    }
   int iSrcPathLen = strSrcPath.toStdString().size();
   int iTarPathLen = strTarPath.toStdString().size();
   qDebug() << "iSrcPathLen" << iSrcPathLen << "iTarPathLen" << iTarPathLen;
   PDU* pdu = mkPDU(iSrcPathLen+iTarPathLen+1);
   pdu->uiType = ENUM_TYPE_COPY_FILE_REQUEST;
   memcpy(pdu->caData, &iSrcPathLen, sizeof(int));
   memcpy(pdu->caData+sizeof(int), &iTarPathLen, sizeof(int));
   memcpy(pdu->caMsg, strSrcPath.toStdString().c_str(), iSrcPathLen);
   memcpy(pdu->caMsg+iSrcPathLen, strTarPath.toStdString().c_str(), iTarPathLen);
   Client::getInstance().sendMsg(pdu);
}



void File::on_renameFile_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if (pItem == NULL) {
        return;
    }
    m_strOldName = pItem->text();
    bool isOk; // 用于判断用户是否点击“确定”
    QString strNewName = QInputDialog::getText(this, "重命名", "命名为:", QLineEdit::Normal, "", &isOk);
    if (!isOk) {
        return;
    }
    if(strNewName.isEmpty()||strNewName.toStdString().size()>32){
       QMessageBox::information(this,"提示","文件名不合法");
        return ;
    }

    //QString strNewPath=m_strCurPath+'/'+m_strOldName;
    int pathLen=sizeof(m_strCurPath.toStdString())+1;
    PDU* pdu=mkPDU(pathLen);
    memcpy(pdu->caData,strNewName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,m_strOldName.toStdString().c_str(),32);
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),pathLen);
    pdu->uiType=ENUM_TYPE_RENAME_FILE_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void File::uploadFile()
{
    Uploader* uploader = new Uploader(m_strUploadFilePath);
    connect(uploader, &Uploader::errorMsgBox, this, &File::uploadError);
    connect(uploader, &Uploader::uploadPDU, &Client::getInstance(), &Client::sendMsg);
    uploader->start();

}

void File::downFile(PDU *pdu)
{
    bool isFile;
    memcpy(&isFile,pdu->caData+32,sizeof(bool));
    if(!isFile){
        QMessageBox::warning(&Index::getInstance(), "提示", "不可直接下载文件夹");
        return ;
    }
    m_iReceiveSize = 0;
    memcpy(&m_iDownloadSize, pdu->caData, sizeof(qint64));
    m_fDownloadFile.setFileName(m_strDownloadFilePath);
    qDebug()<<"m_strDownloadFilePath"<<m_strDownloadFilePath;
    bool ret = m_fDownloadFile.open(QIODevice::WriteOnly);
    if(!ret){
        QMessageBox::warning(&Index::getInstance(), "提示", "文件初始化失败");
        return ;
    }
    PDU* respdu = mkPDU();
    respdu->uiType = ENUM_TYPE_DOWN_FILE_DATA_RESPOND;
    Client::getInstance().sendMsg(respdu);
    qDebug()<<"下载请求发送";
}

void File::downFileData(PDU *pdu)
{
    qDebug()<<"接收一次文件";
    m_fDownloadFile.write(pdu->caMsg, pdu->uiMsgLen);
    m_iReceiveSize += pdu->uiMsgLen;
    if (m_iReceiveSize < m_iDownloadSize) {
        return ;
    }
    m_fDownloadFile.close();
    bool ret = m_iReceiveSize == m_iDownloadSize;
    if(ret){
        QMessageBox::warning(&Index::getInstance(), "提示", "下载文件成功");
    }
    else{
        QMessageBox::warning(&Index::getInstance(), "提示", "下载文件失败");
    }
}
void File::on_downloadFile_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if (pItem == NULL) {
        return;
    }
    m_strDownloadFilePath= QFileDialog::getExistingDirectory(this,"请选择要保存的目标地址")+'/'+pItem->text();
    qDebug()<<"m_strDownloadFilePath"<<m_strDownloadFilePath;
    if (m_strDownloadFilePath.isEmpty()) { // 用户取消选择
        qDebug() << "用户取消选择保存路径";
        return;
    }
    m_strDownFileName=pItem->text();
    qDebug()<<"m_strDownFileName"<<m_strDownFileName;
    QString strSrcPath=m_strCurPath+'/'+m_strDownFileName;
    int srcPathSi=strSrcPath.toStdString().size()+1;
    //int filePathSi=m_strDownloadFilePath.toStdString().size()+1;
    PDU* pdu = mkPDU(srcPathSi+1);
    //memcpy(pdu->caData,&filePathSi, sizeof(int));
    memcpy(pdu->caData, &srcPathSi, sizeof(int));
    memcpy(pdu->caMsg, strSrcPath.toStdString().c_str(),srcPathSi);
    //memcpy(pdu->caMsg,m_strDownloadFilePath.toStdString().c_str(),pathPathSi);
    pdu->uiType=ENUM_TYPE_DOWN_FILE_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void File::on_uploadFil_PB_clicked()
{
    m_strUploadFilePath = QFileDialog::getOpenFileName();
    if (m_strUploadFilePath.isEmpty()) {
        return;
    }
    qDebug() << "m_strUploadFilePath" << m_strUploadFilePath;
    int index = m_strUploadFilePath.lastIndexOf("/");
    QString strFileName = m_strUploadFilePath.right(m_strUploadFilePath.size() - index - 1);
    qDebug() << "strFileName" << strFileName;
    QFile file(m_strUploadFilePath);
    qint64 iFileSize = file.size();
    PDU* pdu = mkPDU(m_strCurPath.toStdString().size());
    pdu->uiType = ENUM_TYPE_UPLOAD_FILE_REQUEST;
    memcpy(pdu->caData, strFileName.toStdString().c_str(), 32);
    memcpy(pdu->caData+32, &iFileSize, sizeof(qint64));
    memcpy(pdu->caMsg, m_strCurPath.toStdString().c_str(), m_strCurPath.toStdString().size());
    Client::getInstance().sendMsg(pdu);

}
