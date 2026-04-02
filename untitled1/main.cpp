#include "mainwindow.h"

#include <QApplication>
#include <QtSql>
#include <QDebug>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QMainWindow w;
    qDebug() << QSqlDatabase::drivers();

    QSqlDatabase db;
    db = QSqlDatabase::addDatabase("QMYSQL"); //添加Mysql数据库

    db.setHostName("127.0.0.1"); // 你的MySQL服务器地址
    db.setPort(3307); // 端口号
    db.setDatabaseName("sys"); // 你的数据库名
    db.setUserName("root"); // 你的数据库用户名
    db.setPassword("123456"); // 你的数据库密码

    bool ok = db.open();
    if(!ok){
        QString err = db.lastError().text();
        qDebug()<<"open database error: "<<err;
    }
    else {
        qDebug()<<"open database succeed";
    }

    db.close();
    w.show();
    return a.exec();
}
