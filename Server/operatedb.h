#ifndef OPERATEDB_H
#define OPERATEDB_H

#include <QObject>
#include <QSqlDatabase>

class OperateDB : public QObject
{
    Q_OBJECT
public:
    QSqlDatabase m_db;
    ~OperateDB();
    void connect();
    static OperateDB& getInstance();
    bool handeRegist(const char *caName,const char *caPwd);
    bool handeLogin(const char *caName,const char *caPwd);
    void handeOffline(const char *caName);
    int  handeFindUser(const char* caName);
    QStringList handleOnlineUser();
    int handleAddFriend(const char* caCurName, const char* caTarName);
    bool handleAddFriendAgree(const char* caCurName, const char* caTarName);
    QStringList handleOnlineFriend(const char* caName);
    bool handleDelFriend(const char* caCurName, const char* caTarName);
signals:
private:
    explicit OperateDB(QObject *parent = nullptr);
    OperateDB(const OperateDB& instance) = delete;
    OperateDB& operator=(const OperateDB&) = delete;
};

#endif // OPERATEDB_H
