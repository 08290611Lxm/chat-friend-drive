#ifndef MSGHANDLER_H
#define MSGHANDLER_H

#include "protocol.h"
#include <QFile>
#include <QString>



class MsgHandler
{
public:
    MsgHandler();
    QFile m_fUploadFile;
    qint64 m_fUploadFileSize;
    qint64 m_fReceiveSize;
    PDU* pdu;
    PDU* regist();
    PDU* login(QString &m_strLoginName);
    PDU* findUser();
    PDU* onlineUSer();
    PDU* addFriend();
    PDU* addFriendAgree();
    PDU* flushFriend();
    PDU* delFriend();
    PDU* chat();
    PDU* mkdir();
    PDU* flushFile();
    PDU* moveFile();
    PDU* delDir();
    PDU* delFile();
    PDU* reNameFile();
    PDU* uploadFile();
    PDU* uploadFileData();
    PDU* shareFile();
    PDU* shareFileAgree();
    bool copyDir(QString strSrcDir, QString strDestDir);

};

#endif // MSGHANDLER_H
