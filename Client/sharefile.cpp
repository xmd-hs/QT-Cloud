#include "sharefile.h"
#include "ui_sharefile.h"
#include "index.h"
#include "client.h"

ShareFile::ShareFile(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ShareFile)
{
    ui->setupUi(this);
}

ShareFile::~ShareFile()
{
    delete ui;
}

void ShareFile::updataFirend_LW()
{
    ui->listWidget->clear();
    QListWidget* firendLW =Index::getInstance().getFirend()->getFirendLW();
    for(int i=0;i<firendLW->count();i++)
    {
        QListWidgetItem* pItem=firendLW->item(i);
        QListWidgetItem* newItem=new QListWidgetItem(*pItem);
        ui->listWidget->addItem(newItem);
    }
}

void ShareFile::on_allSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++)
    {
        ui->listWidget->item(i)->setSelected(true);
    }
}

void ShareFile::on_cancelSelect_PB_clicked()
{
    for(int i=0;i<ui->listWidget->count();i++)
    {
        ui->listWidget->item(i)->setSelected(false);
    }
}

void ShareFile::on_ok_PB_clicked()
{
    QString strShareFilePath=QString("%1/%2").arg(Index::getInstance().getFile()->m_strCurPath).arg(Index::getInstance().getFile()->m_strShareName);
    QList<QListWidgetItem*> items=ui->listWidget->selectedItems();
    PDU*pdu=mkPDU(items.size()*32+strShareFilePath.toStdString().size()+1);
    pdu->uiType=ENUM_TYPE_SHARE_FILE_REQUEST;
    memcpy(pdu->caData,Client::getInstance().strLoginName.toStdString().c_str(),32);
    int iFirendNum=items.size();
    memcpy(pdu->caData+32,&iFirendNum,sizeof(int));
    for(int i=0;i<iFirendNum;i++)
    {
        memcpy(pdu->caMsg+32*i,items[i]->text().toStdString().c_str(),32);
    }
    memcpy(pdu->caMsg+iFirendNum*32,strShareFilePath.toStdString().c_str(),strShareFilePath.size());
    Client::getInstance().sendMsg(pdu);
}
