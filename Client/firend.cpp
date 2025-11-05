#include "firend.h"
#include "protocol.h"
#include "ui_firend.h"
#include<QDebug>
#include <QInputDialog>
#include <QMessageBox>
#include "client.h"
Firend::Firend(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Firend)
{
    ui->setupUi(this);
    m_onlineuser=new Onlineuser;
    m_pChat=new Chat;
}

Firend::~Firend()
{
    delete ui;
    delete m_onlineuser;
    delete m_pChat;
}



void Firend::on_Flush_PB_clicked()
{
    QString strName=QInputDialog::getText(this,"搜索","用户名：");
    if(strName.isEmpty()||strName.toStdString().size()>32)
    {
        QMessageBox::information(this,"提示","输入的用户名不合法！");
        return;
    }
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_FIND_USER_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),strName.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}

void Firend::flushFirend()
{
    QString strName=Client::getInstance().strLoginName;
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_FLUSH_FRIEND_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    Client::getInstance().sendMsg(pdu);
}

QListWidget* Firend::getFirendLW()
{
    return ui->listWidget;
}



void Firend::on_del_PB_clicked()
{
    this->flushFirend();

}

void Firend::on_onlineUser_PB_clicked()
{
    if(m_onlineuser->isHidden())
    {
        m_onlineuser->show();
    }
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_ONLINE_USER_REQUEST;
    Client::getInstance().sendMsg(pdu);
}

void Firend::updateFirendLW(QStringList friendList)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(friendList);
}

void Firend::on_findUser_PB_clicked()
{
    QListWidgetItem* caTar=ui->listWidget->currentItem();
    QString caTarName=caTar->text();
    int ret=QMessageBox::question(this,"提示",QString("是否确认删除%1").arg(caTarName));
    if(ret!=QMessageBox::Yes)
    {
        return ;
    }
    QString caCurName=Client::getInstance().strLoginName;
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_DELETE_FRIEND_REQUEST;
    memcpy(pdu->caData,caCurName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,caTarName.toStdString().c_str(),32);
    Client::getInstance().sendMsg(pdu);
}

void Firend::on_chat_PB_clicked()
{
    QListWidgetItem* pItem=ui->listWidget->currentItem();
    if(!pItem)return ;
    if(m_pChat->isHidden())
    {
        m_pChat->show();
    }
    m_pChat->m_strChatName=pItem->text();
}
