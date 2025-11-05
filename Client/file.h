#ifndef FILE_H
#define FILE_H

#include <QDialog>
#include <QListWidget>
#include "protocol.h"
#include "sharefile.h"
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
    QString m_strMvSrcPath;
    QString m_strMvName;
    QString m_strUploadSrcPath;//要上传的文件所在自己电脑的路径
    QString m_strShareName;
    QList<FileInfo*> m_pFileList;
    ShareFile* m_pShareFile;
    void flushFile();
    void updateFile_LW(QList<FileInfo*> pFileList);
    void uploadFile();
    void errorBox(QString strError);
private slots:
    void on_mkdir_PB_clicked();

    void on_deFile_PB_clicked();

    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

    void on_return_PB_clicked();

    void on_mv_PB_clicked();

    void on_upload_PB_clicked();

    void on_pushButton_clicked();

    void on_share_PB_clicked();

private:
    Ui::File *ui;
};

#endif // FILE_H
