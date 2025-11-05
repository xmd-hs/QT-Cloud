#include "client.h"
#include "index.h"
#include "protocol.h"
#include "ui_client.h"
#include<QFile>
#include<QDebug>
#include <QHostAddress>
#include <QMessageBox>
//#include<>
Client::Client(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Client)
{
    ui->setupUi(this);
    this->loadConfig();
    rh=new ResHandler;
    QObject::connect(&socket,&QTcpSocket::connected,this,&Client::showconnect);
    QObject::connect(&socket,&QTcpSocket::readyRead,this,&Client::recvMsg);
    socket.connectToHost(QHostAddress(m_strIP),m_usPort);
}

Client::~Client()
{
    delete ui;
    delete rh;
}

void Client::loadConfig()
{
    QFile file(":/client.config");
    if(file.open(QIODevice::ReadOnly))
    {
        QString strdata=QString(file.readAll());
        qDebug()<<"strdata"<<strdata;
        QStringList strlist=strdata.split("\r\n");
        m_strIP =strlist[0];
        m_usPort=strlist[1].toUShort();
        m_strRootPath=strlist[2];
        qDebug()<<"id"<<m_strIP<<"port"<<m_usPort<<"m_strRootPath"<<m_strRootPath;
        file.close();
    }
    else
    {
        qDebug()<<"打开文件失败";
    }
}

void Client::showconnect()
{
    qDebug()<<"连接服务器成功";
}

Client& Client::getInstance()
{
    static Client c;
    return c;
}

void Client::recvMsg()
{
    //取出socket中的全部数据
    QByteArray data=this->socket.readAll();
    //buffer是成员变量，代表上一次的剩余数据（半包），将data加到buffer得完整数据
    buffer.append(data);
    //循环处理buffer
    while(buffer.size()>=int(sizeof(PDU)))//先判断buffer的大小是否够一个pdu
    {
        //将buffer转成pdu*,并判断buffer中是否够一个完整消息
        PDU*pdu=(PDU*)buffer.data();
        if(buffer.size()<int(pdu->uiTotaLen))
        {
            break;
        }
        //处理消息并相应
        handleRes(pdu);
        //处理完的消息从buffer中移除
        buffer.remove(0,pdu->uiTotaLen);
    }
}


PDU *Client::readMsg()
{
    qDebug()<<"recvMsg接收消息的长度"<<socket.bytesAvailable();
    uint uiTotalLen=0;
    socket.read((char*)&uiTotalLen,sizeof(uint));
    uint uiMsgLen=uiTotalLen-sizeof(PDU);
    PDU*pdu=mkPDU(uiMsgLen);
    socket.read((char*)pdu+sizeof(uint),pdu->uiTotaLen-sizeof(uint));
    return pdu;
}

void Client::handleRes(PDU *pdu)
{
    rh->pdu=pdu;
    qDebug()<<"pdu->uiTotaLen"<<pdu->uiTotaLen<<"pdu->uiMsgLen"<<pdu->uiMsgLen<<"pdu->uiType"<<pdu->uiType<<"pdu->caData"<<pdu->caData<<"pdu->caData"<<pdu->caData+32<<"pdu->caMsg"<<pdu->caMsg;
    switch(pdu->uiType)
    {
        case ENUM_TYPE_REGIST_RESPOND:{
            rh->regist();
            break;
        }
        case ENUM_TYPE_LOGIN_RESPOND:{
            rh->login();
            break;
        }
        case ENUM_TYPE_FIND_USER_RESPOND:{
            rh->findUser();
            break;
        }
        case ENUM_TYPE__ONLINE_USER_RESPOND:{
            rh->omlineUser();
            break;
        }
        case ENUM_TYPE_ADD_FRIEND_INIT_RESEND:{
            rh->addFirendResend();
            break;
        }
        case ENUM_TYPE_ADD_FRIEND_INIT_RESPOND:{
            rh->addFirendInit();
            break;
        }
        case ENUM_TYPE_ADD_FRIEND_AGREE_RESPOND:{
            rh->addFirendAgree();
            break;
        }
        case ENUM_TYPE_FLUSH_FRIEND_RESPOND:{
            rh->flushFirend();
            break;
        }
        case ENUM_TYPE_DELETE_FRIEND_RESPOND:{
            rh->deleteFriend();
            break;
        }
        case ENUM_TYPE_CHAT_RESEND:{
            rh->chat();
            break;
        }
        case ENUM_TYPE_DIR_FILE_RESPOND:{
            rh->mkDir();
            break;
        }
        case ENUM_TYPE_FLUSH_FILE_RESPOND:{
            rh->flushFile();
            break;
        }
        case ENUM_TYPE_MV_FILE_RESPOND:{
            rh->moveFile();
            break;
        }
        case ENUM_TYPE_UPLOAD_FILE_INIT_RESPOND:{
            rh->uploadFileInit();
            break;
        }
        case ENUM_TYPE_UPLOAD_FILE_DATA_RESPOND:{
            rh->uploadFile();
            break;
        }
        case ENUM_TYPE_SHARE_FILE_RESPOND:{
            rh->shareFileResend();
            break;
        }
        case ENUM_TYPE_SHARE_FILE_AGREE_RESPOND:{
            rh->shareFileAgree();
            break;
        }
        default:
        break;
    }
}

void Client::sendMsg(PDU *pdu)
{
    if(pdu==NULL)return;
    socket.write((char*)pdu,pdu->uiTotaLen);
    qDebug()<<"pdu->uiTotaLen"<<pdu->uiTotaLen
            <<"pdu->uiMsgLen"<<pdu->uiMsgLen
            <<"pdu->uiType"<<pdu->uiType
            <<"pdu->caData"<<pdu->caData
            <<"pdu->caData+32"<<pdu->caData+32
            <<"pdu->caMsg"<<pdu->caMsg;
    free(pdu);
    pdu=NULL;
}


void Client::on_regist_PB_clicked()
{
    QString name=ui->name_PE->text();
    QString pwd=ui->pwd_PE->text();
    if(name.length()==0||pwd.length()==0||name.size()>=32||pwd.size()>=32)
    {
        qDebug()<<"输入的账号或密码不合法";
        return;
    }
    PDU* pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_REGIST_REQUEST;
    memcpy(pdu->caData,name.toStdString().c_str(),32);
    memcpy(pdu->caData+32,pwd.toStdString().c_str(),32);
    this->socket.write((char*)pdu,pdu->uiTotaLen);
    qDebug()<<"pdu->uiTotaLen"<<pdu->uiTotaLen<<"pdu->uiMsgLen"<<pdu->uiMsgLen<<"pdu->uiType"<<pdu->uiType<<"pdu->caData"<<pdu->caData<<"pdu->caData+32"<<pdu->caData+32<<"pdu->caMsg"<<pdu->caMsg;
    free(pdu);
    pdu=NULL;

}

void Client::on_login_PB_clicked()
{
    QString name=ui->name_PE->text();
    QString pwd=ui->pwd_PE->text();
    if(name.size()==0||pwd.size()==0||name.size()>=32||pwd.size()>=32)
    {
        qDebug()<<"输入的账号或密码不合法";
        return;
    }
    strLoginName=name;
    qDebug()<<"strLoginName"<<strLoginName;
    PDU*pdu=mkPDU();
    pdu->uiType=ENUM_TYPE_LOGIN_REQUEST;
    memcpy(pdu->caData,name.toStdString().c_str(),32);
    memcpy(pdu->caData+32,pwd.toStdString().c_str(),32);
    this->socket.write((char*)pdu,pdu->uiTotaLen);
    qDebug()<<"pdu->uiTotaLen"<<pdu->uiTotaLen
            <<"pdu->uiMsgLen"<<pdu->uiMsgLen
            <<"pdu->uiType"<<pdu->uiType
            <<"pdu->caData"<<pdu->caData
            <<"pdu->caData+32"<<pdu->caData+32
            <<"pdu->caMsg"<<pdu->caMsg;
    free(pdu);
    pdu=NULL;
}
