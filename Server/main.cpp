#include "server.h"
#include"operatedb.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Server& server = Server::getInstance();
    server.show();
    Operatedb::getOperatedb().connect();//调用连接函数
    return a.exec();
}
