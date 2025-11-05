#include "clienttask.h"

#include <QThread>

ClientTask::ClientTask()
{

}

ClientTask::ClientTask(MyTcpSocket *socket): socket(socket)
{

}

void ClientTask::run()
{
    connect(socket,&QTcpSocket::readyRead,socket,&MyTcpSocket::recvMsg);
    connect(socket,&QTcpSocket::disconnected,socket,&MyTcpSocket::clientOffline);//client结束后才发送信号
    socket->moveToThread(QThread::currentThread());
}
