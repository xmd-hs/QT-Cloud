#include "index.h"
#include "ui_index.h"

Index::Index(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Index)
{
    ui->setupUi(this);
    ui->friendPage->flushFirend();
    ui->filePage->flushFile();
}



Index &Index::getInstance()
{
    static Index c;
    return c;
}

Index::~Index()
{
    delete ui;
}

Firend *Index::getFirend()
{
    return ui->friendPage;
}

File *Index::getFile()
{
    return ui->filePage;
}
void Index::on_file_PB_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}



void Index::on_friend_PB_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}
