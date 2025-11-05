#ifndef MYTCPSERVER_H
#define MYTCPSERVER_H

#include "mytcpsocket.h"

#include <QObject>
#include <QTcpServer>
#include <QThreadPool>

class MyTcpServer : public QTcpServer
{
    Q_OBJECT
public:
     static MyTcpServer& getInstance();
     void removeSocket(MyTcpSocket *mysocket);
     void resend(QString strName,PDU*pdu);
private:
    MyTcpServer(const MyTcpServer&other)=delete;
    MyTcpServer& operator=(const MyTcpServer&)=delete;
    MyTcpServer();
    void incomingConnection(qintptr handle) override;
    QList<MyTcpSocket*> list;
    QThreadPool threadPool;
};

#endif // MYTCPSERVER_H
