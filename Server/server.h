#ifndef SERVER_H
#define SERVER_H

#include <QWidget>
#include"mytcpserver.h"
QT_BEGIN_NAMESPACE
namespace Ui { class Server; }
QT_END_NAMESPACE

class Server : public QWidget
{
    Q_OBJECT

public:
    void loadConfig();
    ~Server();
    QString m_strIP;
    quint16 m_usPort;
    QString m_strRootPath;
    static Server& getInstance();
private:
    Server(QWidget *parent = nullptr);
    Server(const Server& other)=delete ;
    Server& operator=(const Server&)=delete ;
    Ui::Server *ui;
};
#endif // SERVER_H
