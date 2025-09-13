#include "operatedb.h"
#include<QSqlError>
#include <QSqlQuery>
#include <qdebug.h>
#include <qsqldatabase.h>

OperateDb &OperateDb::getInstance()
{
    static OperateDb instance;
    return instance;
}

OperateDb::~OperateDb()
{
    m_db.close();
}

void OperateDb::connect()
{
    m_db.setHostName("localhost");
    m_db.setPort(3306);
    m_db.setUserName("root");
    m_db.setPassword("");
    m_db.setDatabaseName("test");
    if(m_db.open())
        qDebug()<<"连接成功";
    else{
        qDebug()<<""<<m_db.lastError().text();
    }
}

bool OperateDb::handleRegist(const char *caName, const char *caPwd)
{
    if(caName==NULL||caPwd==NULL)return 0;

    QString sql = QString("select * from user_info where name='%1'").arg(caName);
    qDebug()<<"查询用户是否存在"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||q.next())return 0;

    sql=QString("insert into user_info(name,pwd) value('%1','%2')").arg(caName).arg(caPwd);
    qDebug()<<"插入用户"<<sql;
    return q.exec(sql);
}

bool OperateDb::handleLogin(const char *caName, const char *caPwd)
{
    if(caName==NULL||caPwd==NULL)return 0;

    QString sql = QString("select * from user_info where name='%1'and pwd='%2'").arg(caName).arg(caPwd);
    qDebug()<<"查询用户和密码是否存在"<<sql;
    QSqlQuery q;
    if(!q.exec(sql)||!q.next())return 0;

    sql=QString("update user_info set online=1 where name='%1'and pwd='%2'").arg(caName).arg(caPwd);
    qDebug()<<"更新用户在线状态为1"<<sql;
    return q.exec(sql);
}

void OperateDb::handOffline(const char *caName)
{
    if(caName==NULL)return ;
    QString sql=QString("update user_info set online=0 where name='%1'").arg(caName);
    QSqlQuery q;
    q.exec(sql);
    qDebug()<<"更新用户在线状态为0"<<sql;
    return ;
}

int OperateDb::handeFindUser(const char *caName)
{
    if(caName==NULL)return -1;
    QString sql=QString("select online from user_info where name='%1'").arg(caName);
    QSqlQuery q;
    q.exec(sql);
    qDebug()<<"通过用户名查找online字段"<<sql;
    if(q.next()){
        return q.value(0).toInt();
    }
    return 2;
}

QStringList OperateDb::handeOnlineUser()
{
    QString sql="select name from user_info where online =1";
    QSqlQuery q;
    QStringList res;
    q.exec(sql);
    while(q.next()){
       res.append(q.value(0).toString());
    }

    return  res;
}

int OperateDb::handlADDFriend(const char *caCurName, const char *caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return -1;
    QString sql=QString(R"(select *from friend
                        where
                          (user_id=(select id from user_info where name='%1')
                          and
                          friend_id=(select id from user_info where name='%2'))
                        or
                          (user_id=(select id from user_info where name='%2')
                          and
                          friend_id=(select id from user_info where name='%1'))
                        )").arg(caCurName).arg(caTarName);
    qDebug()<<"查询是否是好友"<<sql;
    QSqlQuery q;
    q.exec(sql);
    if(q.next()){
        return 2;
    }
    sql=QString("select online from user_info where name='%1'").arg(caTarName);
    q.exec(sql);
    qDebug()<<"目标用户是否在线"<<sql;

    if(q.next()){
        return q.value(0).toInt();
    }
    return -1;
}

bool OperateDb::handlADDFriendAgree(const char *caCurName, const char *caTarName)
{
    if(caCurName==NULL||caTarName==NULL)return 0;
    QString sql=QString(R"(
                        insert into friend(user_id,friend_id)
                        select u1.id,u2.id
                        from user_info u1,user_info u2
                        where u1.name='%1' and u2.name='%2'
                        )").arg(caCurName).arg(caTarName);
    QSqlQuery q;
    return q.exec(sql);
}

QStringList OperateDb::handleOnlineFriend(const char *caName)
{
    QStringList res;
        if (caName == NULL) {
            return res;
        }
        QString sql = QString(R"(
              select name from user_info
              where id in
              (
                select user_id from friend where
                friend_id=(select id from user_info where name='%1')
                union
                select friend_id from friend where
                user_id=(select id from user_info where name='%1')
              )
              and online=1;
              )").arg(caName);
        QSqlQuery q;
        q.exec(sql);
        while (q.next()) {
            res.append(q.value(0).toString());
        }
        return res;

}

bool OperateDb::handleDelFriend(const char *caCurName, const char *caTarName)
{
    if (caCurName == NULL || caTarName == NULL) {
        return false;
    }
    QString sql = QString(R"(
              select * from friend
              where
              (
                user_id=(select id from user_info where name='%1')
                and
                friend_id=(select id from user_info where name='%2')
              )
              or
              (
                user_id=(select id from user_info where name='%2')
                and
                friend_id=(select id from user_info where name='%1')
              );
                  )").arg(caCurName).arg(caTarName);
    qDebug() << "查询是否是好友 sql" << sql;
    QSqlQuery q;
    q.exec(sql);
    if (!q.next()) {
        return false;
    }
    sql = QString(R"(
              delete from friend
              where
              (
                user_id=(select id from user_info where name='%1')
                and
                friend_id=(select id from user_info where name='%2')
              )
              or
              (
                user_id=(select id from user_info where name='%2')
                and
                friend_id=(select id from user_info where name='%1')
              );
                  )").arg(caCurName).arg(caTarName);
    qDebug() << "删除好友 sql" << sql;
    return q.exec(sql);

}
OperateDb::OperateDb(QObject *parent) : QObject(parent)
{
    m_db=QSqlDatabase::addDatabase("QMYSQL");
}
