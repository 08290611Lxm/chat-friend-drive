#ifndef RESHANDLER_H
#define RESHANDLER_H

#include "protocol.h"



class ResHandler
{
public:
    ResHandler();
    PDU* pdu;
    void regist();
    void login();
    void findUser();
    void onlineUser();
    void addFriend();
    void addFriendResend();
    void addFriendAgree();
    void flushFriend();
    void delFriend();
    void chat();
    void mkdir();
    void flushFile();
    void moveFile();
    void delDir();
    void delFile();
    void reNameFile();
    void uploadFile();
    void uploadFileData();
    void shareFile();
    void shareFileRequest();
    void shareFileAgree();
};

#endif // RESHANDLER_H
