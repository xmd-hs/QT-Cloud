#include "onlineuser.h"
#include "ui_onlineuser.h"
#include "client.h"
#include "protocol.h"
Onlineuser::Onlineuser(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Onlineuser)
{
    ui->setupUi(this);
}

Onlineuser::~Onlineuser()
{
    delete ui;
}

void Onlineuser::updateOnlineUser(QStringList list)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(list);
}

void Onlineuser::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString strCurName=Client::getInstance().strLoginName;
    QString strTarName=item->text();
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_REQUEST;
    qDebug()<<"strCurName"<<strCurName<<"strTarName"<<strTarName;
    memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strTarName.toStdString().c_str(),32);
    qDebug()<<"9 pdu->caData"<<pdu->caData<<"9 pdu->caData+32"<<pdu->caData+32;
    Client::getInstance().sendMsg(pdu);

}
