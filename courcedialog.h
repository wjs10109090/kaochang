        #ifndef COURCEDIALOG_H
#define COURCEDIALOG_H

#include <QDialog>

namespace Ui {
class CourceDialog;
}

class CourceDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CourceDialog(QWidget *parent = nullptr);
    ~CourceDialog();

private slots:
    void on_pushButton_clicked();

signals:
    void towindow(QString &kemu,int renshu);

private:
    Ui::CourceDialog *ui;
};

#endif // COURCEDIALOG_H
