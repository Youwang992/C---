#include "downloader.h"

#include <qfile.h>
#include <qthread.h>

Downloader::Downloader(QString strDownloadFilePath)
{
    m_strDownloadFilePath = strDownloadFilePath;
}

void Downloader::start()
{
    QThread* thread=new QThread;
    this->moveToThread(thread);
    connect(thread,&QThread::started,this,&Downloader::downloadFile);
    connect(this, &Downloader::finished, thread, &QThread::quit);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);

    thread->start();
}

void Downloader::downloadFile()
{
    QFile file(m_strDownloadFilePath);
    if (!file.open(QIODevice::ReadOnly)) {
        emit finished();
        return;
    }

    while (true) {
        PDU* pdu = mkPDU(4096);
        pdu->uiType = ENUM_TYPE_DOWN_FILE_DATA_RESPOND;
        qint64 ret = file.read(pdu->caMsg, 4096);
        if (ret == 0) {
            break;
        }
        if (ret < 0) {
            break;
        }
        pdu->uiMsgLen = ret;
        pdu->uiTotalLen = ret + sizeof (PDU);
        emit uploadPDU(pdu);
    }
    file.close();
    emit finished();
}
