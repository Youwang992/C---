#ifndef DOWNLOADER_H
#define DOWNLOADER_H

#include "protocol.h"

#include <QObject>

class Downloader:public QObject
{
    Q_OBJECT
public:
    Downloader(QString strDownloadFilePath);
    QString m_strDownloadFilePath;
    void start();
public slots:
    void downloadFile();
signals:
    void finished();
    void uploadPDU(PDU* pdu);
};

#endif // DOWNLOADER_H
