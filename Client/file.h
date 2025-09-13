#ifndef FILE_H
#define FILE_H

#include "protocol.h"
#include "sharefile.h"

#include <QDialog>
#include <qfile.h>
#include <qlistwidget.h>

namespace Ui {
class File;
}

class File : public QDialog
{
    Q_OBJECT

public:
    explicit File(QWidget *parent = nullptr);
    ~File();
    QString m_strUserPath;
    QString m_strCurPath;
    void flushFile();
    void updateFileList(QList<FileInfo*> pFileList);
    QList<FileInfo*> m_pFileList;
    QString m_strMvName;
    QString m_strMvPath;
    QString m_strUploadFilePath;
    QString m_strShareFileName;
    QString m_strOldName;
    QString m_strDownloadFilePath;
    QString m_strDownFileName;
    qint64 m_iDownloadSize;
    qint64 m_iReceiveSize;
    QFile m_fDownloadFile;
    void uploadFile();
    ShareFile* m_pShareFile;
    void downFile(PDU* pdu);
    void downFileData(PDU* pdu);

private slots:
    void on_mkDir_PB_clicked();

    void on_flushFile_PB_clicked();



    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

    void on_return_PB_clicked();

    void on_mvFile_PB_clicked();

    void on_uploadFil_PB_clicked();

    void on_delFile_PB_clicked();

    void on_shareFile_PB_clicked();

    void on_copyFile_PB_clicked();


    void on_renameFile_PB_clicked();

    void on_downloadFile_PB_clicked();

public slots:
    void uploadError(QString strError);
private:
    Ui::File *ui;
};

#endif // FILE_H
