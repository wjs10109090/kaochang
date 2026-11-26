#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFile>
#include <QMessageBox>
#include <QRandomGenerator>
#include "mysql.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //打开摄像头
    if(vc.open(0))
    {
        startTimer(50);
    }
    // 检查分类器是否加载成功
    classifier = CascadeClassifier("D:/opencv/opencv3.4-install/install/etc/haarcascades/haarcascade_frontalface_alt2.xml");
    if (classifier.empty()) {
        qDebug() << "【严重错误】级联分类器 XML 文件加载失败！请检查路径是否正确。";
    } else {
        qDebug() << "分类器加载成功！";
    }
    //人脸识别器初始化
    //判断模型文件是否存在
    QFile file("face.xml");
    if(file.exists())
    {
        //存在，加载
        recognizer = LBPHFaceRecognizer::load<LBPHFaceRecognizer>("face.xml");
    }
    else
    {
        //不存在，创建
        recognizer = LBPHFaceRecognizer::create();
    }
    //人脸识别可信度阈值
    recognizer->setThreshold(150);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::timerEvent(QTimerEvent *)
{
    //摄像头中提取一帧图像，保存在frame中
    vc >> frame;
    if(frame.empty())
        return;
    //翻转y轴
    flip(frame,frame,1);
    // 转灰度图
    Mat gray;
    cvtColor(frame, gray, CV_BGR2GRAY);
    // 可选：直方图均衡化，提高暗光下的识别率
    equalizeHist(gray, gray);
    // 清空上一帧的识别结果
    FindFaceRect.clear();
    // 识别
    classifier.detectMultiScale(gray, FindFaceRect);
    // 画框
    if(FindFaceRect.size()>0){
        rectangle(frame, FindFaceRect[FindFaceRect.size()-1], Scalar(0, 0, 255), 2);
    //qt界面显示画面
    QImage img(
        frame.data, //指针
        frame.cols, //宽
        frame.rows,//高
        frame.cols*frame.channels(),//每行通道数
        QImage::Format_BGR888//图像类型
    );
    QPixmap p = QPixmap::fromImage(img);
    //显示一帧图像
    ui->label_2->setPixmap(p);
    //图像自适应
    ui->label_2->setScaledContents(true);
    }
}

void MainWindow::receiveData(QString &kemu, int renshu)
{
    qDebug() << "课程:" << kemu << " 人数:" << renshu;

    this->stuCount = renshu; // 【修复】原代码 stuCount=stuCount 赋值错误
    //显示信息
    ui->label->setText(QString("课程：%1  人数：%2").arg(kemu).arg(renshu));

    //创建左侧网格布局
    for(int i = 0;i<renshu;i++){
        //动态创建label控件
        QLabel* label = new QLabel(this);
        //给label设置控件
        label->setPixmap(QPixmap(":/tx1.png"));
        //图片自适应
        label->setScaledContents(true);
        //座位格子美化样式（objectName 用于标记是否已占用，不在此修改）
        label->setStyleSheet(
            "QLabel { background: #f7fbff; border: 1px solid #c3d5e8; border-radius: 6px; margin: 2px; }"
        );
        //网格布局
        ui->gridLayout->addWidget(label,i/6,i%6);
    }
    this->show();   // 显示主窗口
}


//开始考试
void MainWindow::on_pushButton_clicked()
{
    //容错，无人脸
    if(FindFaceRect.size()<=0)
    {
        QMessageBox::information(this,"提示","未找到学生");
        return;
    }

    //判断是否有空位
    if(map_stus.size() == stuCount)
    {
        QMessageBox::information(this,"提示","座位已满");
        return;
    }

    //一.将考试的学生人脸信息保存到模型文件中（录入过程）
    //1.截取人脸部分
    Mat face = frame(FindFaceRect[FindFaceRect.size()-1]).clone();
    //2.统一操作 1。转灰度 2.统一尺寸
    Mat gray;
    cvtColor(face,gray,CV_BGR2GRAY);
    cv::resize(gray,gray,Size(100,100));
    //3.保存到录入人脸的容器中 vector<Mat>
    vector<Mat> studyFaces;
    studyFaces.push_back(gray);
    //4.保存录入人脸图片对应的标签容器 vector<int>
    //插入人脸
    bool ok = MySql::getMysql().insertStudent(ui->lineEdit->text());
    if(!ok)
    {
        QMessageBox::information(this,"提示","数据库插入失败");
        return;
    }
    //获取label
    int label = MySql::getMysql().getStudentLabel();
    if(label == -1)
    {
        QMessageBox::information(this,"提示","数据库标签异常");
        return;
    }
    qDebug()<<"录入学生标签为："<<label;
    vector<int>studyLabels;
    studyLabels.push_back(label);

    //5.人脸识别器 更新和保存到模型文件中face.xml;(人脸信息+标签)
    recognizer->update(studyFaces,studyLabels);
    recognizer->save("face.xml");


    //(二) 左侧网格布局中，随机抽取一个位置给学生
      PosAndName pos;
      do
      {
          //随机生成一个行，一个列
          int num = rand()%stuCount;//34  0~34 -->16
          pos.row =  num/6;//行
          pos.column = num%6;//列
          pos.stuName = ui->lineEdit->text();//姓名

      }while( changeLabelImg(face , pos , 0)   );

      //添加到map容器中
    map_stus[label] = pos;
    QMessageBox::information(this,"提示","录入成功，请开始考试！！");

  }

  //返回值：判断参数2的行列是否有人，是否重复 有人：true  没有人：false
  //参数1：选座时，要显示的人脸图片
  //参数2：自定义结构体，取出学生的 行 列 姓名
  //参数3：标志位  flag：0 选座，开始考试     flag：1 结束考试
  bool MainWindow::changeLabelImg(Mat face, PosAndName value, int flag)
  {
      //通过行和列的信息，在网格布局中 找到对应的label
      //返回值：父类类型的指针
      QWidget* widget = ui->gridLayout->itemAtPosition(value.row, value.column)->widget();

      //父子类指针的转换
      //QLabel* label = (QLabel*)widget;
      //dynamic_cast 要求：继承下，父类有虚函数
      QLabel* label = dynamic_cast<QLabel*>( widget  );
      if(label == nullptr)
      {
          //转换失败了
          return false;
      }

      //3.标志位判断flag  == 1：结束考试
      //更改label内容： 姓名 结束考试
      if(flag == 1)
      {
          label->setText(value.stuName+"结束考试");
      }

      //1.判断行列对应的位置是否重复
      //获取label的属性， 0：没有人 1：重复
      QString objectName = label->objectName();
      if(objectName == "1")
      {
          return true;
      }

      label->setObjectName("1");

      //2.标志位判断flag  == 0：选座
      //参数1的人脸图片在 对应的label上显示
      if(flag == 0)
      {
          QImage img( face.data,face.cols,face.rows,face.cols*face.channels(),
                      QImage::Format_BGR888);
          label->setPixmap(QPixmap::fromImage(img));
      }


      //3.标志位判断flag  == 1：结束考试
      //更改label内容： 姓名 结束考试
      if(flag == 1)
      {
          label->setText(value.stuName+"结束考试");
      }
      return false;
  }

//结束考试
void MainWindow::on_pushButton_3_clicked()
{
    if(FindFaceRect.size()<=0)
    {
        QMessageBox::information(this,"提示","未找到学生");
        return;
    }
   //(一)更新界面
   //1.获取待预测的人脸图片
    Mat face = frame(FindFaceRect[FindFaceRect.size()-1]).clone();
    //2.统一操作 1。转灰度 2.统一尺寸
    Mat gray;
    cvtColor(face,gray,CV_BGR2GRAY);
    cv::resize(gray,gray,Size(100,100));
   //2.人脸识别器预测识别
    int label = -1;
    double confidence =0;
    recognizer->predict(gray,label,confidence);
    if(label == -1)
    {
        QMessageBox::information(this,"提示","未找到人脸");
        return;
    }
   //3.map容器查询，按照key--》查询val
    if(!map_stus.count(label))
    {
        QMessageBox::information(this,"提示","未找到学生");
//        PosAndName pos = map_stus[label];
        return;
    }
    PosAndName pos = map_stus[label];
    qDebug()<<"学生姓名："<<pos.stuName;
    //    auto iter = map_stus.find(label);
//    if(iter != map_stus.end())
//    {
//        iter->second;
//    }
   //4.弹窗提示，是否结束考试
    int chose = QMessageBox::information(this,"提示",pos.stuName+"确认结束考试吗",QMessageBox::Ok|QMessageBox::Cancel);
   if(chose == QMessageBox::Ok)
   {
       changeLabelImg(Mat(),pos,1);
       MySql::getMysql().updateStopTime(label);
   }
    //5.更新界面，value（行，列，姓名）

   //(二)更新数据库的结束考试时间

}
//导出文件
//导出文件
void MainWindow::on_pushButton_2_clicked()
{
    vector<StuData>infos;
    MySql::getMysql().seleStuAllInfo(infos);
    QFile file("data.csv");

    // 【修复1】设置写入时强制使用 UTF-8 编码
    QTextStream stream(&file);
 //   stream.setCodec("UTF-8");

    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        QMessageBox::information(this, "提示", "导出文件创建失败！");
        return;
    }

    // 【修复2】写入 BOM 头，防止 Excel 打开时中文乱码
 //   stream << QChar(0xFEFF);

    QList<QString>titles = {"标签","姓名","开始时间","结束时间"};
    for(auto t:titles){
        stream << t << ",";
    }
    stream << '\n';

    for(auto temp:infos)
    {
        int label = temp.label;
        QString name = temp.name;
        QString start = temp.start.toString("yyyy-MM-dd hh:mm:ss");
        QString stop = temp.stop.toString("yyyy-MM-dd hh:mm:ss");
        stream << label << "," << name << "," << start << "," << stop;
        stream << '\n';
    }

    file.close();
    QMessageBox::information(this,"提示","导出完成");
}
