#ifndef INDEX_H
#define INDEX_H

#include <QDialog>
#include "firend.h"
#include "file.h"
namespace Ui {
class Index;
}

class Index : public QDialog
{
    Q_OBJECT

public:
    static Index& getInstance();
    ~Index();
    Firend*getFirend();
    File* getFile();
private:
    explicit Index(QWidget *parent = nullptr);
    Index(const Index&other)=delete;
    Index& operator=(const Index&)=delete;

private slots:

    void on_file_PB_clicked();

    void on_friend_PB_clicked();

private:
    Ui::Index *ui;
};

#endif // INDEX_H
