#include "courcedialog.h"
#include "ui_courcedialog.h"
//#include "MainWindow.h"

CourceDialog::CourceDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CourceDialog)
{
    ui->setupUi(this);
    //循环向下拉菜单中，添加人数选项
    for(int i=30;i<=50;i++)
    {
        ui->comboBox->addItem(QString::number(i));
    }
}

CourceDialog::~CourceDialog()
{
    delete ui;
}

void CourceDialog::on_pushButton_clicked()
{
    QString kemu =  ui->lineEdit->text();
    int renshu = ui->comboBox->currentText().toInt();

//   Mainwindow * mw = new Mainwindow();

    emit towindow(kemu,renshu);
    this->accept();
}
