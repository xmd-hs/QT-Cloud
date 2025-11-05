#include "file.h"
#include "ui_file.h"
#include "client.h"
#include "uploader.h"
#include "index.h"
#include <QApplication>
#include <QFileDialog>
#include <qinputdialog.h>
#include <qmessagebox.h>
File::File(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::File)
{
    ui->setupUi(this);
    m_strUserPath=QString("%1/%2").arg(Client::getInstance().m_strRootPath).arg(Client::getInstance().strLoginName);
    m_strCurPath=m_strUserPath;
    m_pShareFile=new ShareFile;
}

File::~File()
{
    delete ui;
    delete m_pShareFile;
}

void File::flushFile()
{
    PDU*pdu=mkPDU(this->m_strCurPath.toStdString().size()+1);
    pdu->uiType=ENUM_TYPE_FLUSH_FILE_REQUEST;
    memcpy(pdu->caMsg,this->m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}

void File::updateFile_LW(QList<FileInfo*> pFileList)
{
    //释放并清空m_pFileList
    foreach (FileInfo*pFileInfo, m_pFileList) {
        delete pFileInfo;
    }
    m_pFileList.clear();
    m_pFileList=pFileList;
    //清空并将文件信息放在列表框中
    ui->listWidget->clear();
    foreach (FileInfo *pFileInfo, pFileList) {
        QListWidgetItem* item=new QListWidgetItem;
        if(pFileInfo->caType==0)
        {
            item->setIcon(QIcon(QPixmap(":/dir.png")));
        }
        else if(pFileInfo->caType==1)
        {
            item->setIcon(QIcon(QPixmap(":/file.png")));
        }
        item->setText(pFileInfo->caName);
        //qDebug()<<pFileInfo->caName;
        ui->listWidget->addItem(item);
    }
}

void File::uploadFile()
{
    Uploader*uploader=new Uploader(m_strUploadSrcPath);
    connect(uploader,&Uploader::errorMsgBox,this,&File::errorBox);
    connect(uploader,&Uploader::uploadPDU,&Client::getInstance(),&Client::sendMsg);
    uploader->start();
}

void File::errorBox(QString strError)
{
     QMessageBox::information(&Index::getInstance(),"提示",strError);
}

void File::on_mkdir_PB_clicked()
{
    QString strPoth=QInputDialog::getText(this,"搜索","文件名：");
    if(strPoth.isEmpty()||strPoth.toStdString().size()>32)
    {
        QMessageBox::information(this,"提示","输入的文件名不合法！");
        return;
    }
    PDU*pdu=mkPDU(m_strCurPath.size()+1);
    pdu->uiType=ENUM_TYPE_DIR_FILE_REQUEST;
    memcpy(pdu->caData,strPoth.toStdString().c_str(),32);
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.size());
    Client::getInstance().sendMsg(pdu);
}

void File::on_deFile_PB_clicked()
{
    this->flushFile();
}

void File::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    foreach(FileInfo*pFileInfo,this->m_pFileList)
    {
        if(pFileInfo->caName==item->text()&&pFileInfo->caType!=0)
        {
            return;
        }
    }
    m_strCurPath=QString("%1/%2").arg(m_strCurPath).arg(item->text());
    flushFile();
}

void File::on_return_PB_clicked()
{
    if(m_strCurPath==m_strUserPath){
        return;
    }
    int index=m_strCurPath.lastIndexOf("/");
    m_strCurPath=m_strCurPath.remove(index,m_strCurPath.size()-index);
    flushFile();
}

void File::on_mv_PB_clicked()
{
    if(ui->mv_PB->text()=="移动文件")
    {
        QListWidgetItem* item=ui->listWidget->currentItem();
        if(item==NULL)
        {
            QMessageBox::information(this,"移动文件","请选择要移动的文件");
            return ;
        }
        QMessageBox::information(this,"移动文件","请选择要移动到的文件夹");
        ui->mv_PB->setText("确认/取消");
        m_strMvSrcPath=m_strCurPath;
        m_strMvName=item->text();
        return;
   }
   QString strSrcPath=QString("%1/%2").arg(m_strMvSrcPath).arg(m_strMvName);//要移动的文件所在的路径
   QListWidgetItem* pItem=ui->listWidget->currentItem();
   QString strTarPath;
   if(pItem==NULL)
   {
       strTarPath=m_strCurPath+"/"+m_strMvName;
   }
   else
   {
       foreach(FileInfo* pfileInfo,m_pFileList)
       {
           if(pfileInfo->caName==pItem->text()&&pfileInfo->caType!=0)
           {
               QMessageBox::information(this,"移动文件","选择的不是文件夹");
               return;
           }
       }
      strTarPath=QString("%1/%2/%3").arg(m_strCurPath).arg(pItem->text()).arg(m_strMvName);
   }
   ui->mv_PB->setText("移动文件");
   int ret= QMessageBox::information(this,"移动文件","是否确认移动到选中的路径下？","确认","取消");
   if(ret!=0)
   {
       return ;
   }
   int iSrcLen=strSrcPath.toStdString().size();
   int iTarLen=strTarPath.toStdString().size();
   PDU*pdu=mkPDU(iSrcLen+iTarLen+1);
   pdu->uiType=ENUM_TYPE_MV_FILE_REQUEST;
   memcpy(pdu->caData,&iSrcLen,sizeof(int));
   memcpy(pdu->caData+sizeof(int),&iTarLen,sizeof(int));
   memcpy(pdu->caMsg,strSrcPath.toStdString().c_str(),iSrcLen);
   memcpy(pdu->caMsg+iSrcLen,strTarPath.toStdString().c_str(),iTarLen);
   Client::getInstance().sendMsg(pdu);
}

void File::on_upload_PB_clicked()
{
    //定义上传文件原路径的成员变量，后面要用它打开文件
    m_strUploadSrcPath.clear();
    //通过文件弹窗获取路径
    m_strUploadSrcPath=QFileDialog::getOpenFileName();
    //从路径取出文件名
    QString strFileName=m_strUploadSrcPath.right(m_strUploadSrcPath.size()-m_strUploadSrcPath.lastIndexOf('/')-1);
    QFile file(m_strUploadSrcPath);
    //获取文件大小
    qint64 iFileSize=file.size();
    //文件大小和文件名放在caData中，当前路径放在caMsg中
    PDU*pdu=mkPDU(m_strCurPath.toStdString().size());
    pdu->uiType=ENUM_TYPE_UPLOAD_FILE_INIT_REQUEST;
    memcpy(pdu->caData,strFileName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,&iFileSize,sizeof (qint64));
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}

void File::on_pushButton_clicked()
{

}

void File::on_share_PB_clicked()
{
    QListWidgetItem* item=ui->listWidget->currentItem();
    if(item==NULL)
    {
        QMessageBox::information(this,"移动文件","请选择要分享的文件");
        return ;
    }
    m_pShareFile->updataFirend_LW();
    m_strShareName=item->text();
    if(m_pShareFile->isHidden())
    {
        m_pShareFile->show();
    }
}
