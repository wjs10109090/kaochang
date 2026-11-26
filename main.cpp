#include "mainwindow.h"
#include "courcedialog.h"
//#include "ui_courcedialog.h"
#include <QApplication>
#include <QObject>
int main(int argc, char *argv[])
{
    //窗口控件显示不全，让程序适配高分辨率
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication a(argc, argv);

    //统一界面样式
    a.setStyleSheet(
        "QMainWindow, QDialog { background: #eef2f7; font-family: 'Microsoft YaHei'; }"
        "QGroupBox { "
        "  font-family: 'Microsoft YaHei'; font-size: 13px; font-weight: bold; color: #1e3a5f;"
        "  border: 1px solid #b8c9dc; border-radius: 8px; margin-top: 12px;"
        "  background: #ffffff; padding: 6px;"
        "}"
        "QGroupBox::title { subcontrol-origin: margin; left: 14px; padding: 0 6px; color: #1e3a5f; }"
        "QPushButton { "
        "  font-family: 'Microsoft YaHei'; font-size: 13px; font-weight: bold; color: #ffffff;"
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #3a86c8,stop:1 #1e5f9e);"
        "  border: 1px solid #164e83; border-radius: 8px; padding: 6px 12px;"
        "}"
        "QPushButton:hover { "
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #4a9adf,stop:1 #2670b8);"
        "  border: 1px solid #1e6ba8;"
        "}"
        "QPushButton:pressed { background: #164e83; border: 1px solid #0f3459; }"
        "QLineEdit, QComboBox { "
        "  font-family: 'Microsoft YaHei'; font-size: 13px; color: #1e3a5f;"
        "  background: #ffffff; border: 1px solid #b8c9dc; border-radius: 6px; padding: 4px 8px;"
        "  selection-background-color: #3a86c8;"
        "}"
        "QLineEdit:focus, QComboBox:focus { border: 2px solid #00bcd4; }"
        "QComboBox::drop-down { border: none; width: 24px; }"
        "QComboBox QAbstractItemView { "
        "  background: #ffffff; border: 1px solid #b8c9dc; selection-background-color: #3a86c8;"
        "}"
        "QStatusBar { background: #dce6f0; color: #1e3a5f; font-family: 'Microsoft YaHei'; }"
        "QMessageBox { font-family: 'Microsoft YaHei'; }"
    );

    //改变程序启动窗口
    CourceDialog dlg;
    MainWindow w;
    QObject::connect(&dlg,&CourceDialog::towindow,&w,&MainWindow::receiveData);

    dlg.show();
    return a.exec();
}
