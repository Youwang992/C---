#include "downloader.h"
#include <QThread>
#include <QDebug>
#include <QMessageBox>

Downloader::Downloader(QString strDownloadFilePath)
    : m_strDownloadFilePath(strDownloadFilePath), m_iReceivedSize(0), m_iTotalSize(0)
{
}

Downloader::~Downloader()
{
    if (m_file.isOpen()) {
        m_file.close();
    }
}

void Downloader::start()
{
    QThread* thread = new QThread;
    this->moveToThread(thread);
    connect(thread, &QThread::started, this, &Downloader::downloadFile);
    connect(this, &Downloader::finished, thread, &QThread::quit);
    connect(thread, &QThread::finished, thread, &QThread::deleteLater);
    connect(this, &Downloader::finished, this, &Downloader::deleteLater);
    
    thread->start();
}

void Downloader::downloadFile()
{
    if (!m_file.open(QIODevice::WriteOnly)) {
        emit errorMsgBox("下载文件：创建文件失败");
        emit finished();
        return;
    }
    
    qDebug() << "开始下载文件到：" << m_strDownloadFilePath;
}

void Downloader::setFileSize(qint64 size)
{
    m_iTotalSize = size;
    qDebug() << "文件总大小：" << size;
}

void Downloader::writeData(char* data, qint64 len)
{
    qint64 ret = m_file.write(data, len);
    if (ret < 0) {
        emit errorMsgBox("下载文件：写入文件失败");
        emit finished();
        return;
    }
    
    m_iReceivedSize += ret;
    qDebug() << "已接收：" << m_iReceivedSize << "/" << m_iTotalSize;
    
    if (isDownloadComplete()) {
        m_file.close();
        emit downloadComplete();
        emit finished();
    }
}

bool Downloader::isDownloadComplete()
{
    return m_iReceivedSize >= m_iTotalSize && m_iTotalSize > 0;
}