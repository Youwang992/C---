#ifndef FRIEND_H
#define FRIEND_H

#include "chat.h"
#include "onlineuser.h"

#include <QDialog>

namespace Ui {
class Friend;
}

class Friend : public QDialog
{
    Q_OBJECT

public:
    explicit Friend(QWidget *parent = nullptr);
    ~Friend();
    OnlineUser * m_pOnlineUser;
    Chat* m_pChat;
    void flushFriend();
    void updateFriendList(QStringList friendList);
    QListWidget* getFriend_LW();

private slots:
    void on_findUser_PB_clicked();

    void on_onlineUser_PB_clicked();

    void on_flushFriend_PB_clicked();

    void on_delFriend_PB_clicked();

    void on_vhat_PB_clicked();

private:
    Ui::Friend *ui;
};

#endif // FRIEND_H
