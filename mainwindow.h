#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QFile>
#include "mysql.h"
#include <vector>
#include <QMainWindow>
#include <QDebug>
#include <QGradient>
#include <QWidget>
using namespace std;

//opencv
#include <opencv2/opencv.hpp>
using namespace cv;

//定时器事件
#include <QTimerEvent>

//人脸
#include <opencv2/face.hpp>
using namespace cv::face;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

#include <map>

//随机数
#include <cstdlib>
#include <ctime>
//自定义结构体，用来保存考生信息
struct PosAndName
{
    int column;
    int row;
    QString stuName;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    //重写定时器事件
    void timerEvent(QTimerEvent *);

public slots:
    void receiveData(QString &kemu,int renshu);

private slots:
    void on_pushButton_clicked();
    
    void on_pushButton_3_clicked();

    void on_pushButton_2_clicked();

private:
    //返回值 判断参数2的行列是否有人，有人true，没人false
    //参数1，选座时要显示的人脸图片
    //参数2，自定义结构体，取出学生的行，列，姓名
    //参数3，标志位 flag：0，开始考试  1，结束考试
    bool changeLabelImg(Mat face,PosAndName value,int flag);

private:
    Ui::MainWindow *ui;
    VideoCapture vc;
    Mat frame;
    CascadeClassifier classifier;
    //保存人脸容器
    vector<Rect> FindFaceRect;
    //人脸识别器对象
    Ptr<FaceRecognizer>recognizer;
    //选择的学生数量
    int stuCount;
    //容器用来存储参加考试的学生的信息
    map<int,PosAndName>map_stus;
};
#endif // MAINWINDOW_H
