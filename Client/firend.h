#ifndef FIREND_H
#define FIREND_H

#include <QDialog>
#include "onlineuser.h"
#include"chat.h"
namespace Ui {
class Firend;
}

class Firend : public QDialog
{
    Q_OBJECT

public:
    explicit Firend(QWidget *parent = nullptr);
    ~Firend();
    Onlineuser*m_onlineuser;
    Chat *m_pChat;
    void updateFirendLW(QStringList friendList);
    void flushFirend();
    QListWidget* getFirendLW();
private slots:
    void on_Flush_PB_clicked();
    void on_del_PB_clicked();
    void on_onlineUser_PB_clicked();
    void on_findUser_PB_clicked();

    void on_chat_PB_clicked();

private:
    Ui::Firend *ui;
};

#endif // FIREND_H
