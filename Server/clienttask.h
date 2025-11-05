#ifndef CLIENTTASK_H
#define CLIENTTASK_H

#include "mytcpsocket.h"

#include <QObject>
#include <QRunnable>



class ClientTask:public QObject,public QRunnable
{
public:
    ClientTask();
    ClientTask(MyTcpSocket*socket);
    MyTcpSocket* socket;
    void run() override;
};

#endif // CLIENTTASK_H
