#include "mytcpsocket.h"
#include "mytcpserver.h"
#include "operatedb.h"
#include "protocol.h"
#include<QDebug>
#include "msghandler.h"
MyTcpSocket::MyTcpSocket()
{
    mh=new MsgHandler;
    //connect(this,&QTcpSocket::readyRead,this,&MyTcpSocket::recvMsg);
    //connect(this,&QTcpSocket::disconnected,this,&MyTcpSocket::clientOffline);//client结束后才发送信号
}
PDU *MyTcpSocket::readMsg()
{
    qDebug()<<"recvMsg接收消息的长度"<<this->bytesAvailable();
    uint uiTotalLen=0;
    this->read((char*)&uiTotalLen,sizeof(uint));
    uint uiMsgLen=uiTotalLen-sizeof(PDU);
    PDU*pdu=mkPDU(uiMsgLen);
    this->read((char*)pdu+sizeof(uint),pdu->uiTotaLen-sizeof(uint));
    return pdu;

}
PDU *MyTcpSocket::handleMsg(PDU *pdu)
{
         qDebug()<<"handleMsg pdu->uiTotaLen"<<pdu->uiTotaLen
                 <<"pdu->uiMsgLen"<<pdu->uiMsgLen
                 <<"pdu->uiType"<<pdu->uiType
                 <<"pdu->caData"<<pdu->caData
                 <<"pdu->caData+32"<<pdu->caData+32
                 <<"pdu->caMsg"<<pdu->caMsg;
     mh->pdu=pdu;
     PDU*respdu=NULL;
     switch(pdu->uiType)
     {
        case ENUM_TYPE_REGIST_REQUEST:{
            respdu=mh->regist();
            break;
        }
        case ENUM_TYPE_LOGIN_REQUEST:{
            respdu=mh->login(this->strLoginName);
            break;
        }
        case ENUM_TYPE_FIND_USER_REQUEST:{
            respdu=mh->findUser();
            break;
        }
        case ENUM_TYPE_ONLINE_USER_REQUEST:{
            respdu=mh->onlineUser();
            break;
        }
        case ENUM_TYPE_ADD_FRIEND_INIT_REQUEST:{
            respdu=mh->addFirendInit();
            break;
        }
        case ENUM_TYPE_ADD_FRIEND_AGREE_REQUEST:{
            respdu=mh->FirendAgree();
            break;
        }
        case ENUM_TYPE_FLUSH_FRIEND_REQUEST:{
            respdu=mh->flushFirend();
            break;
        }
        case ENUM_TYPE_DELETE_FRIEND_REQUEST:{
            respdu=mh->deleteFirend();
            break;
        }
        case ENUM_TYPE_CHAT_REQUEST:{
            respdu=mh->chat();
            break;
        }
        case ENUM_TYPE_DIR_FILE_REQUEST:{
            respdu=mh->mkDir();
            break;
        }
        case ENUM_TYPE_FLUSH_FILE_REQUEST:{
            respdu=mh->flushFile();
            break;
        }
        case ENUM_TYPE_MV_FILE_REQUEST:{
            respdu=mh->moveFile();
            break;
        }
        case ENUM_TYPE_UPLOAD_FILE_INIT_REQUEST:{
            respdu=mh->uploadFileInit();
            break;
        }
        case ENUM_TYPE_UPLOAD_FILE_DATA_REQUEST:{
             respdu=mh->uploadFileData();
             break;
        }
        case ENUM_TYPE_SHARE_FILE_REQUEST:{
              respdu=mh->shareFile();
              break;
        }
        case ENUM_TYPE_SHARE_FILE_AGREE_REQUEST:{
              respdu=mh->shareFileAgree();
              break;
        }
        default:
         break;
     }
     return respdu;
}
void MyTcpSocket::recvMsg()
{
    //取出socket中的全部数据
    QByteArray data=this->readAll();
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
        PDU*respdu=handleMsg(pdu);
        fendMsg(respdu);
        //处理完的消息从buffer中移除
        buffer.remove(0,pdu->uiTotaLen);
    }

}

void MyTcpSocket::fendMsg(PDU* pdu)
{
    if(pdu==NULL)return ;
    this->write((char*)pdu,pdu->uiTotaLen);
    qDebug()<<"respdu->uiTotaLen"<<pdu->uiTotaLen
            <<"respdu->uiMsgLen"<<pdu->uiMsgLen
            <<"respdu->uiType"<<pdu->uiType
            <<"respdu->caData"<<pdu->caData
            <<"respdu->caMsg"<<pdu->caMsg;
    free(pdu);
    pdu=NULL;
}

void MyTcpSocket::clientOffline()
{
    Operatedb::getOperatedb().handOffline(this->strLoginName.toStdString().c_str());
    MyTcpServer::getInstance().removeSocket(this);
}

QString &MyTcpSocket::getName()
{
    return strLoginName;
}

MyTcpSocket::~MyTcpSocket()
{
    delete mh;
}


