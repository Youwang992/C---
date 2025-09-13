#ifndef DOWNLOADER_H
#define DOWNLODAER_H

#include "protocol.h"

#include <QObject>

class Downloader
{
    Q_OBJECT
public:
    Downloader(QString strUploadFilePath);
    QString m_strDownloadFilePath;
    void start();
public slots:
    void downloadFile();
signals:
    void finished();
    void errorMsgBox(QString err);
    void uploadPDU(PDU* pdu);
};

#endif // DOWNLODAER_H
