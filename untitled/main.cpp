#include <QCoreApplication>
#include <QtSql>
#include <QDebug>
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // Set up code that uses the Qt event loop here.
    // Call a.quit() or a.exit() to quit the application.
    // A not very useful example would be including
    // #include <QTimer>
    // near the top of the file and calling
    // QTimer::singleShot(5000, &a, &QCoreApplication::quit);
    // which quits the application after 5 seconds.

    // If you do not need a running Qt event loop, remove the call
    // to a.exec() or use the Non-Qt Plain C++ Application template.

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

    return a.exec();
}
