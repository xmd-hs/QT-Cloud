#include "client.h"
#include "uploader.h"

#include <QFile>
#include <QThread>
#include<QDebug>
Uploader::Uploader()
{

}

Uploader::Uploader(const QString strFilePath):m_strUploadSrcPath(strFilePath)
{

}

void Uploader::start()
{
    QThread*thread=new QThread;
    this->moveToThread(thread);
    connect(thread,&QThread::started,this,&Uploader::uploadFile);
    connect(this,&Uploader::finished,thread,&QThread::quit);//quit让线程退出事件循环
    connect(thread,&QThread::finished,thread,&QThread::deleteLater);//由线程发送的finished信号（不是自己定义的），删除线程对象
    thread->start();
}

void Uploader::uploadFile()
{
    QFile file(m_strUploadSrcPath);
    if(!file.open(QIODevice::ReadOnly))
    {
        emit errorMsgBox("打开文件失败");
        emit finished();
        return;
    }
    PDU*pdu=mkPDU(4096);
    pdu->uiType=ENUM_TYPE_UPLOAD_FILE_DATA_REQUEST;
    while (true) {
        qint64 ret=file.read(pdu->caMsg,4096);
        qDebug()<<"qint64 ret"<<ret;
        if(ret==0)
        {
            break;
        }
        if(ret<0)
        {
            emit errorMsgBox("读取文件失败");
            emit finished();
            return;
        }
        pdu->uiMsgLen=ret;
        pdu->uiTotaLen=ret+sizeof (PDU);
        emit uploadPDU(pdu);
    }
    emit finished();
}
