#ifndef DOWNLOADER_H
#define DOWNLOADER_H

#include "protocol.h"

#include <QObject>
#include <QFile>

class Downloader : public QObject
{
    Q_OBJECT
public:
    Downloader(QString strDownloadFilePath);
    ~Downloader();
    QString m_strDownloadFilePath;
    QFile m_file;
    qint64 m_iReceivedSize;
    qint64 m_iTotalSize;
    void start();
    void setFileSize(qint64 size);
    void writeData(char* data, qint64 len);
    bool isDownloadComplete();
    
public slots:
    void downloadFile();
    
 signals:
    void finished();
    void errorMsgBox(QString err);
    void downloadComplete();
};

#endif // DOWNLOADER_H