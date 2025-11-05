#include "chat.h"
#include "client.h"
#include "ui_chat.h"

Chat::Chat(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Chat)
{
    ui->setupUi(this);
}

Chat::~Chat()
{
    delete ui;
}

void Chat::updateShow_TE(QString strMrg)
{
    ui->show_TE->append(strMrg);
}

void Chat::on_send_PB_clicked()
{
    QString sendMsg=ui->input_LE->text();
    if(sendMsg.isEmpty())
    {
        return ;
    }
    ui->input_LE->clear();
    QString caCurName=Client::getInstance().strLoginName;
    this->updateShow_TE(QString("%1:%2").arg(caCurName).arg(sendMsg));
    PDU*pdu=mkPDU(sendMsg.toStdString().size()+1);
    pdu->uiType=ENUM_TYPE_CHAT_REQUEST;
    memcpy(pdu->caData,caCurName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,this->m_strChatName.toStdString().c_str(),32);
    memcpy(pdu->caMsg,sendMsg.toStdString().c_str(),sendMsg.toStdString().size());
    Client::getInstance().sendMsg(pdu);
}
