#ifndef MYTCPSOCKET_H
#define MYTCPSOCKET_H
#include "msghandler.h"
#include "protocol.h"

#include <QObject>
#include <qtcpsocket.h>

class MyTcpSocket : public QTcpSocket
{
    Q_OBJECT
public:
    MyTcpSocket();
    PDU* readMsg();
    PDU*handleMsg(PDU*pdu);
    void recvMsg();
    void fendMsg(PDU*pdu);
    void clientOffline();
    MsgHandler*mh;
    QString strLoginName;
    QByteArray buffer;
    QString& getName();
    ~MyTcpSocket();
};

#endif // MYTCPSOCKET_H
