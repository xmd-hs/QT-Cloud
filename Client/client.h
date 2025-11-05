#ifndef CLIENT_H
#define CLIENT_H

#include <QWidget>
#include<QTcpSocket>
#include<protocol.h>
#include "reshandler.h"
QT_BEGIN_NAMESPACE
namespace Ui { class Client; }
QT_END_NAMESPACE

class Client : public QWidget
{
    Q_OBJECT

public:
    ~Client();
    void loadConfig();
    QString m_strIP;
    quint16 m_usPort;
    QString m_strRootPath;
    QTcpSocket socket;
    QByteArray buffer;
    void showconnect();
    static Client& getInstance();
    void recvMsg();
    QString strLoginName;
    ResHandler*rh;
    PDU*readMsg();
    void handleRes(PDU*pdu);
    void sendMsg(PDU* pdu);//向服务器中写，并打印查看对错，销毁pdu
private slots:
    void on_regist_PB_clicked();

    void on_login_PB_clicked();

private:
    Client(QWidget *parent = nullptr);
    Client(const Client& other)=delete;
    Client& operator=(const Client&)=delete;
    Ui::Client *ui;
};
#endif // CLIENT_H
