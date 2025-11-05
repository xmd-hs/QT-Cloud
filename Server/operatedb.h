#ifndef OPERATEDB_H
#define OPERATEDB_H

#include <QObject>
#include<QSqlDatabase>

class Operatedb : public QObject
{
    Q_OBJECT
public:
    static Operatedb& getOperatedb();
    void connect();//连接数据库
    ~Operatedb();
    bool handleRegit(const char*a,const char*b);
    bool handleLogin(const char*caName,const char* caPwd);
    void handOffline(const char*caName);
    int handleHandUser(const char*caName);
    int handleAddFirend(const char*caCurName,const char*caTarName);
    bool handleAddFirendagree(const char*caCurName,const char*caTarName);
    QStringList handleFlushFirend(const char*strName);
    QStringList handleOnlineUser();
    bool handleDelFirend(const char*caCurName,const char*caTarName);
private:
    explicit Operatedb(QObject *parent = nullptr);
    Operatedb(const Operatedb&other)=delete;
    Operatedb& operator=(const Operatedb&)=delete;
    QSqlDatabase m_db;
signals:

};

#endif // OPERATEDB_H
