#include "mytcpserver.h"

#include "server.h"
#include "ui_server.h"
#include<QDebug>
#include <qfile.h>

Server::Server(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Server)
{
    ui->setupUi(this);
    this->loadConfig();
    MyTcpServer::getInstance().listen(QHostAddress(m_strIP),m_usPort);
}

void Server::loadConfig()
{
    QFile file(":/server.config");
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

Server::~Server()
{
    delete ui;
}

Server &Server::getInstance()
{
    static Server server;
    return server;
}



