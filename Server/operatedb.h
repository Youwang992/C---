#ifndef OPERATEDB_H
#define OPERATEDB_H

#include <QObject>
#include <QSqlDatabase>

class OperateDb : public QObject
{
    Q_OBJECT
public:
    static OperateDb& getInstance();
    QSqlDatabase m_db;
    ~OperateDb();
    void connect();
    bool handleRegist(const char *caName,const char* caPwd);
    bool handleLogin(const char *caName,const char* caPwd);
    void handOffline(const char *caName);
    int handeFindUser(const char *caName);
    QStringList handeOnlineUser();
    int handlADDFriend(const char *caCurName,const char* caTarName);
    bool  handlADDFriendAgree(const char *caCurName,const char* caTarName);
    QStringList handleOnlineFriend(const char *caName);
    bool handleDelFriend(const char *caCurName,const char* caTarName);

private:
    explicit OperateDb(QObject *parent = nullptr);
    OperateDb(const OperateDb& instance)=delete;
    OperateDb& operator=(const OperateDb&)=delete;
signals:

};

#endif // OPERATEDB_H
