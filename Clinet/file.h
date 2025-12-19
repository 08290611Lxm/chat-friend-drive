#ifndef FILE_H
#define FILE_H

#include "protocol.h"
#include "sharefile.h"

#include <QListWidget>
#include <QWidget>

namespace Ui {
class File;
}

class File : public QWidget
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
    QString m_strMvPath;
    QString m_strMvName;
    QString m_strUploadFilePath;
    QString m_strShareFileName;
    void uploadFile();
    ShareFile* m_pShareFile;
private slots:
    void on_mkDir_PB_clicked();

    void on_flushFile_PB_clicked();

    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

    void on_return_PB_clicked();

    void on_mvFile_PB_clicked();

    void on_delDir_PB_clicked();

    void on_delFile_PB_clicked();

    void on_renameFile_PB_clicked();

    void on_uploadFile_PB_clicked();

    void on_shareFile_PB_clicked();

public slots:
    void uploadError(QString strError);
private:
    Ui::File *ui;
};

#endif // FILE_H
