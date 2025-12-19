#include "client.h"
#include "index.h"
#include "reshandler.h"

#include <QMessageBox>


ResHandler::ResHandler()
{

}

void ResHandler::regist()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        QMessageBox::information(&Client::getInstance(), "提示" ,"注册成功");
    }
    else{
        QMessageBox::warning(&Client::getInstance(),"提示","注册失败");
    }
}

void ResHandler::login()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().show();
        Index::getInstance().setWindowTitle(QString("首页-%1").arg(Client::getInstance().m_strLoginName));
        Client::getInstance().hide();
    }
    else{
        QMessageBox::warning(&Client::getInstance(),"提示","登录失败");
}
}

void ResHandler::findUser()
{
    char caName[32] = {'\0'};
    memcpy(caName,pdu->caData,32);
    int ret;
    memcpy(&ret,pdu->caData+32,sizeof(int));
    if(ret == 2){
        QMessageBox::information(&Index::getInstance(),"提示",QString("%1不存在").arg(caName));
    }
    else if(ret == -1){
        QMessageBox::information(&Index::getInstance(),"提示","查询失败");
    }
    else if(ret == 0){
        QMessageBox::information(&Index::getInstance(),"提示",QString("%1不在线").arg(caName));
    }
    else if(ret == 1){
        int ret = QMessageBox::information(&Index::getInstance(),"提示",QString("%1在线").arg(caName),"添加好友","取消");
        qDebug()<<"查找用户请求添加好友 ret"<<ret;
        if(ret == 0){
            QString strCurName = Client::getInstance().m_strLoginName;
            QString strTarName = caName;
            PDU* pdu = mkPDU();
            pdu->uiType = ENMU_MSG_TYPE_ADD_FRIEND_REQUEST;
            memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
            memcpy(pdu->caData+32,strTarName.toStdString().c_str(),32);
            qDebug()<<"查找用户 addFriend";
            Client::getInstance().sendMsg(pdu);
        }

    }
}

void ResHandler::onlineUser()
{
    int iSize = pdu->uiMsgLen/32;
    char caName[32] = {'\0'};
    QStringList res;
    for(int i =0; i<iSize; i++){
        memcpy(caName,pdu->caMsg+i*32,32);
        res.append(caName);
    }
    Index::getInstance().getFrend()->m_pOnline_user->updateUserList(res);
}

void ResHandler::addFriend()
{
    int ret;
    memcpy(&ret,pdu->caData,sizeof(int));
    if(ret == 2){
        QMessageBox::information(&Index::getInstance(),"提示","该用户已经是好友");
    }
    else if(ret == -1){
        QMessageBox::information(&Index::getInstance(),"提示","查询失败");
    }
    else if(ret == 0){
        QMessageBox::information(&Index::getInstance(),"提示","该用户不在线");
    }
}

void ResHandler::addFriendResend()
{
    char caName[32] = {'\0'};
    memcpy(caName,pdu->caData,32);
    int ret = QMessageBox::question(&Index::getInstance(),"提示",QString("是否同意'%1'的添加好友请求？").arg(caName));
    if(ret != QMessageBox::Yes){
        return;
    }
    PDU* respdu = mkPDU();
    respdu->uiType =  ENMU_MSG_TYPE_ADD_FRIEND_AGREE_REQUEST;
    memcpy(respdu->caData,pdu->caData,64);
    Client::getInstance().sendMsg(respdu);
}

void ResHandler::addFriendAgree()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFrend()->flushFriend();
    }
    else{
        QMessageBox::warning(&Client::getInstance(),"提示","添加好友失败");
    }
}

void ResHandler::flushFriend()
{
    int iSize = pdu->uiMsgLen/32;
    QStringList res;
    char caName[32] = {'\0'};
    for(int i =0; i<iSize; i++){
        memcpy(caName,pdu->caMsg+i*32,32);
        res.append(caName);
    }
    Index::getInstance().getFrend()->updateFriendList(res);
}

void ResHandler::delFriend()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFrend()->flushFriend();
    }
    else{
        QMessageBox::warning(&Client::getInstance(),"提示","删除好友失败");
    }
}

void ResHandler::chat()
{
    Chat* c = Index::getInstance().getFrend()->m_pChat;
    if(c->isHidden()){
        c->show();
    }
    char caChatName[32] = {'\0'};
    memcpy(caChatName,pdu->caData,32);
    c->strChatName = caChatName;
    c->setWindowTitle(caChatName);
    c->addShow_TE(QString("%1 : %2").arg(caChatName).arg(pdu->caMsg));
}

void ResHandler::mkdir()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }
    else{
        QMessageBox::warning(&Index::getInstance(),"提示","创建文件夹失败");
    }
}

void ResHandler::flushFile()
{
    int iCount = pdu->uiMsgLen/sizeof(FileInfo);
    qDebug()<<"iCount"<<iCount;
    QList<FileInfo*> pFileList;
    for(int i =0; i< iCount;i++){
        FileInfo* pFileInfo = new FileInfo;
        memcpy(pFileInfo,pdu->caMsg+i*sizeof(FileInfo),sizeof(FileInfo));
        pFileList.append(pFileInfo);
    }
    Index::getInstance().getFile()->updateFileList(pFileList);
}

void ResHandler::moveFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }
    else{
        QMessageBox::warning(&Index::getInstance(),"提示","移动文件失败");
    }
}

void ResHandler::delDir()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }
    else{
        QMessageBox::warning(&Index::getInstance(),"提示","删除文件夹失败");
    }
}

void ResHandler::delFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }
    else{
        QMessageBox::warning(&Index::getInstance(),"提示","删除文件失败");
    }
}

void ResHandler::reNameFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->flushFile();
    }
    else{
        QMessageBox::warning(&Index::getInstance(),"提示","修改文件名失败");
    }
}

void ResHandler::uploadFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret){
        Index::getInstance().getFile()->uploadFile();
        qDebug()<<"uploadFileDate";
    }
    else{
        QMessageBox::warning(&Index::getInstance(),"提示","服务器初始化失败");
    }
}

void ResHandler::uploadFileData()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    if (ret) {
       Index::getInstance().getFile()->flushFile();
    } else {
       QMessageBox::warning(&Index::getInstance(), "提示", "上传文件失败");
    }

}

void ResHandler::shareFile()
{
    QMessageBox::information(Index::getInstance().getFile(), "分享文件", "文件已分享");
}

void ResHandler::shareFileRequest()
{
    QString strSharePath = QString(pdu->caMsg);
    int index = strSharePath.lastIndexOf('/');
    QString strShareName = strSharePath.right(strSharePath.size() - index -1);
    int ret = QMessageBox::question(&Index::getInstance(), "分享文件", QString("%1 分享文件: %2\n是否接收").arg(pdu->caData).arg(strShareName));
    if(ret != QMessageBox::Yes){
        return;
    }
    PDU* respdu = mkPDU(pdu->uiMsgLen);
    respdu->uiType = ENMU_MSG_TYPE_SHARE_FILE_AGREE_REQUEST;
    QString strName = Client::getInstance().m_strLoginName;
    memcpy(respdu->caData, strName.toStdString().c_str(), 32);
    memcpy(respdu->caMsg, pdu->caMsg, pdu->uiMsgLen);
    qDebug()<<"shareFileRequest";
    Client::getInstance().sendMsg(respdu);
}

void ResHandler::shareFileAgree()
{
    bool ret;
    memcpy(&ret, pdu->caData, sizeof(bool));
    if (ret) {
       Index::getInstance().getFile()->flushFile();
    } else {
       QMessageBox::warning(&Index::getInstance(), "提示", "分享文件失败");
    }
}
