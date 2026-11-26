#include "mysql.h"

MySql MySql::mysql;
MySql::MySql()
{
    //1.设置数据库驱动
    db = QSqlDatabase::addDatabase("QSQLITE");
    //2.生成数据库文件名称 构建目录下 xxx.db
    db.setDatabaseName("kaochang.db");
    //query和数据库db绑定
    query = (QSqlQuery)db;
    //3.打开数据库
    db.open();
    //4.创建表
    QString sql = "create table if not exists stu_info(stu_label integer primary key autoincrement,stu_name varchar(20),start_time datetime,stop_time date_time)";
    bool ok;
    ok = query.exec(sql);
    if(ok)
        qDebug()<<"成功";
    else
        qDebug()<<"失败";

}

MySql &MySql::getMysql()
{
    return mysql;
}

bool MySql::insertStudent(QString name)
{
    query.prepare("INSERT into stu_info  (stu_name , start_time )  VALUES (?, datetime( 'now' , 'localtime' ) );");
    query.bindValue(0,name);
    return query.exec();
}

int MySql::getStudentLabel()
{
    //执行查询语句
    query.exec("SELECT last_insert_rowid();");
    int label = -1;
    //提取查询结果集
    if(query.next())
    {
        label = query.value(0).toInt();
    }
    return label;
}

bool MySql::updateStopTime(int label)
{
    query.prepare("UPDATE stu_info set stop_time = datetime('now','localtime')  where stu_label = ?;");
    query.bindValue(0,label);
    return query.exec();
}

void MySql::seleStuAllInfo(vector<StuData> &v)
{
    query.exec("select * from stu_info;");
    while(query.next())
    {
        int label = query.value(0).toInt();
        QString name = query.value(1).toString();
        QDateTime start = query.value(2).toDateTime();
        QDateTime stop = query.value(3).toDateTime();

        //创建临时结构体
        StuData data(label,name,start,stop);
        //结构体存入容器
        v.push_back(data);
    }
}
