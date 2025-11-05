#include "clienttask.h"
#include "mytcpserver.h"
#include "mytcpsocket.h"
#include<QDebug>
MyTcpServer &MyTcpServer::getInstance()
{
    static MyTcpServer c;
    return c;
}

MyTcpServer::MyTcpServer()
{
    threadPool.setMaxThreadCount(8);
}

void MyTcpServer::incomingConnection(qintptr handle)
{
     qDebug()<<"新客户端连接";
     qDebug()<<"handle"<<handle;
     MyTcpSocket* pTcpSocket=new MyTcpSocket;
     pTcpSocket->setSocketDescriptor(handle);
     list.append(pTcpSocket);
     ClientTask* task=new ClientTask(pTcpSocket);
     threadPool.start(task);
}

void MyTcpServer::resend(QString strName, PDU *pdu)
{
    if(pdu==NULL)return ;
    for(int i=0;i<list.size();i++)
    {
        qDebug()<<"strLoginName"<<strName;
        if(list[i]->strLoginName==strName)
        {
            list[i]->write((char*)pdu,pdu->uiTotaLen);
            qDebug()<<"resend pdu->uiTotaLen"<<pdu->uiTotaLen
                    <<"pdu->uiMsgLen"<<pdu->uiMsgLen
                    <<"pdu->uiType"<<pdu->uiType
                    <<"pdu->caData"<<pdu->caData
                    <<"pdu->caMsg"<<pdu->caMsg;
        }
    }
}

void MyTcpServer::removeSocket(MyTcpSocket *mysocket)
{
    list.removeOne(mysocket);
    mysocket->deleteLater();
    mysocket=NULL;
}


