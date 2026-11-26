#ifndef MYSQL_H
#define MYSQL_H

#include <QObject>

#include <QSqlDatabase>
#include <QSqlQuery>

#include <QDebug>

#include <vector>
using namespace std;
#include <QDateTime>
//数据库一条数据的结构体
struct StuData
{
    int label;
    QString name;
    QDateTime start;
    QDateTime stop;

    StuData(int label,QString name,QDateTime start,QDateTime stop):label(label),name(name),start(start),stop(stop)
    {}
};

//数据库管理类 1.负责初始化数据库 2.创建表3.增删改查
class MySql
{
    MySql();
    MySql(const MySql& other);
    static MySql mysql;
    //数据库对象
    QSqlDatabase db;
    //执行sql语句对象
    QSqlQuery query;

public:
    static MySql& getMysql();

    //数据库操作功能函数

    //录入学生时，插入学生信息
    bool insertStudent(QString name);
    //录入学生时，获取主键标签值
     int getStudentLabel();

     //更新结束时间
     bool updateStopTime(int label);

     //导出到文件 参数为容器的引用
     void seleStuAllInfo(vector<StuData> &v);
};



#endif // MYSQL_H
