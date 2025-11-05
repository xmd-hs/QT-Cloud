#include "operatedb.h"
#include<QDebug>
#include<QSqlError>
#include<QSqlQuery>
Operatedb &Operatedb::getOperatedb()
{
    static Operatedb m_operatedb;
    return m_operatedb;
}

void Operatedb::connect()
{
    m_db.setHostName("localhost");//主机名称
    m_db.setDatabaseName("sqll");//数据库名
    m_db.setPort(3306);//端口号
    m_db.setUserName("root");//用户名
    m_db.setPassword("123456");//密码，默认密码
    if(m_db.open())
    {
        qDebug()<<"数据库连接成功";
    }
    else
    {
        qDebug()<<"数据库连接失败"<<m_db.lastError().text();
    }
}

Operatedb::~Operatedb()
{
    m_db.close();
}

bool Operatedb::handleRegit(const char *a, const char *b)
{
    if(a==NULL||b==NULL)return false;
    //判断用户是否存在
    QString sql=QString("select *from user_info where name='%1'").arg(a);
    qDebug()<<"handleRegit 查询用户是否存在"<<sql;
    QSqlQuery q;
    if(!q.exec(sql))//exec:执行sql语句，执行成功返回true 否则返回false  next:取结果集当中的结果，返回值是结果存不存在，开始时next位于结果集之前
    {
        return false;
    }
    if(q.next())return false;
    //添加用户
    sql=QString("insert into user_info(name,pwd) values('%1','%2')").arg(a).arg(b);
    qDebug()<<"handleRegit 添加用户"<<sql;
    return q.exec(sql);
}

bool Operatedb::handleLogin(const char *caName, const char *caPwd)
{
    if(caName==NULL||caPwd==NULL)return false;
    QString sql=QString("select *from user_info where name='%1'and pwd='%2'").arg(caName).arg(caPwd);
    qDebug()<<"handleLogin 查询用户是否存在"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||!q.next())return false;
    QString sqll=QString("update user_info  set online=1 where name='%1'and pwd='%2'").arg(caName).arg(caPwd);
    qDebug()<<"handleLogin 更新用户在线状态"<<sqll;
    return q.exec(sqll);
}

void Operatedb::handOffline(const char *caName)
{
    if(caName==NULL)return;
    QString sql=QString("update user_info set online=0 where name='%1'").arg(caName);
    qDebug()<<"将状态转换为0"<<sql;
    QSqlQuery q;
    q.exec(sql);
}

int Operatedb::handleHandUser(const char *caName)
{
    if(caName==NULL)return -2;
    QString sql=QString("select online from user_info where name='%1'").arg(caName);
    qDebug()<<"查找用户是否存在并且查看是否在线"<<sql;
    QSqlQuery q;
    q.exec(sql);
    if(q.next())
    {
        return q.value(0).toInt();
    }
    return -1;
}

int Operatedb::handleAddFirend(const char *caCurName, const char *caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return -1;
    qDebug()<<caCurName<<caTarName;
    QString sql=QString(R"(select * from firend where(
                        (user_id=(select id from user_info where name='%1')and firend_id=(select id from user_info where name='%2'))
                        or
                        (user_id=(select id from user_info where name='%2')and firend_id=(select id from user_info where name='%1'))
                        )").arg(caCurName).arg(caTarName);
    qDebug()<<"sql"<<sql;
    QSqlQuery q;
    q.exec(sql);
    if(q.next())
    {
        return -2;
    }
    sql=QString("select online from user_info where name='%1'").arg(caTarName);
    qDebug()<<"sql"<<sql;
    q.exec(sql);
    if(q.next())
    {
        return q.value(0).toInt();
    }
    return -1;
}

bool Operatedb::handleAddFirendagree(const char *caCurName, const char *caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return false;
    QString sql=QString(R"(insert into firend(user_id,friend_id)
                        select u1.id,u2.id from user_info u1,user_info u2 where u1.name='%1'and u2.name='%2')").arg(caCurName).arg(caTarName);
    QSqlQuery q;
    return q.exec(sql);
}

QStringList Operatedb::handleFlushFirend(const char *strName)
{
    QString sql=QString(R"(select name from user_info where online=1 and id in (
                        select user_id from friend
                        where friend_id=(select id from user_info where name='%1')
                        union
                        select friend_id from friend
                        where user_id=(select id from user_info where name='%1')
                      ))").arg(strName);
    QSqlQuery q;
    q.exec(sql);
    QStringList list;
    while(q.next())
    {
        list.append(q.value(0).toString());
    }
    return list;
}

QStringList Operatedb::handleOnlineUser()
{
    QString sql=QString("select name from user_info where online=1");
    QSqlQuery q;
    q.exec(sql);
    QStringList list;
    while(q.next())
    {
        list.append(q.value(0).toString());
    }
    return list;
}

bool Operatedb::handleDelFirend(const char *caCurName, const char *caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return false;
    QString sql=QString(R"(delete from friend where
                        (
                         user_id=(select id from user_info where name='%1')
                         and
                         friend_id=(select id from user_info where name='%2')
                         )
                         or
                         (
                         friend_id=(select id from user_info where name='%1')
                         and
                         user_id=(select id from user_info where name='%2')
                         ))").arg(caCurName).arg(caTarName);
    qDebug()<<"sql"<<sql;
    QSqlQuery q;
    return q.exec(sql);
}


Operatedb::Operatedb(QObject *parent) : QObject(parent)
{
    m_db=QSqlDatabase::addDatabase("QMYSQL");
}
