#include "msghandler.h"
#include "mytcpserver.h"
#include "operatedb.h"
#include "server.h"
#include "string.h"
#include <QDebug>
#include <QDir>
MsgHandler::MsgHandler()
{

}

PDU *MsgHandler::regist()
{
    char caName[32] = {'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32] = {'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    bool ret = OperateDB::getInstance().handeRegist(caName, caPwd);
    qDebug()<<"regist ret"<<ret;
    if(ret){
        QDir dir;
        bool mkRet = dir.mkdir(QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(caName));
        qDebug()<<"mkdir ret"<<mkRet;
    }
    PDU* respdu = mkPDU();
    memcpy(respdu->caData,&ret,sizeof(bool));
    respdu->uiType = ENMU_MSG_TYPE_REGIST_RESPOND;
    qDebug()<<"regist";
    return respdu;
}

PDU *MsgHandler::login(QString &m_strLoginName)
{
    char caName[32] = {'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32] = {'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    bool ret = OperateDB::getInstance().handeLogin(caName, caPwd);
    qDebug()<<"login ret"<<ret;
    if(ret){
         m_strLoginName = caName;
    }
    PDU* respdu = mkPDU();
    memcpy(respdu->caData,&ret,sizeof(bool));
    respdu->uiType = ENMU_MSG_TYPE_LOGIN_RESPOND;
    qDebug()<<"login";
    return respdu;
}

PDU *MsgHandler::findUser()
{
    char caName[32] = {'\0'};
    memcpy(caName,pdu->caData,32);
    int ret = OperateDB::getInstance().handeFindUser(caName);
    qDebug()<<"findUser ret"<<ret;
    PDU* respdu = mkPDU();
    memcpy(respdu->caData,caName,32);
    memcpy(respdu->caData+32,&ret,sizeof(int));
    respdu->uiType =  ENMU_MSG_TYPE_FIND_USER_RESPOND;
    qDebug()<<"findUser";
    return respdu;
}

PDU *MsgHandler::onlineUSer()
{
    QStringList res = OperateDB::getInstance().handleOnlineUser();
    qDebug()<<"Online res.size"<<res.size();
    PDU* respdu = mkPDU(res.size()*32);
    for(int i=0; i<res.size(); i++){
        memcpy(respdu->caMsg+i*32,res[i].toStdString().c_str(),32);
    }
    respdu->uiType = ENMU_MSG_TYPE_ONLINE_USER_RESPOND;
    qDebug()<<"onlineUser";
    return respdu;
}

PDU *MsgHandler::addFriend()
{
    char caCurName[32] = {'\0'};
    memcpy(caCurName,pdu->caData,32);
    char caTarName[32] = {'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    int ret = OperateDB::getInstance().handleAddFriend(caCurName,caTarName);
    qDebug()<<"addFriend ret"<<ret;
    if(ret == 1){
        MyTcpServer::getInstance().resand(caTarName,pdu);
    }
    PDU* respdu = mkPDU();
    respdu->uiType = ENMU_MSG_TYPE_ADD_FRIEND_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(int));
    qDebug()<<"addFriend";
    return respdu;
}

PDU *MsgHandler::addFriendAgree()
{
    char caCurName[32] = {'\0'};
    memcpy(caCurName,pdu->caData,32);
    char caTarName[32] = {'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    bool ret = OperateDB::getInstance().handleAddFriendAgree(caCurName,caTarName);
    qDebug()<<"addFriendAgree ret"<<ret;
    if(ret){
        PDU* respdu = mkPDU();
        respdu->uiType = ENMU_MSG_TYPE_ADD_FRIEND_AGREE_RESPOND;
        memcpy(respdu->caData,&ret,sizeof(bool));
        MyTcpServer::getInstance().resand(caCurName,respdu);
        qDebug()<<"addFriendAgree";
        return respdu;
    }
}

PDU *MsgHandler::flushFriend()
{
    char caName[32] = {'\0'};
    memcpy(caName,pdu->caData,32);
    QStringList res;
    res = OperateDB::getInstance().handleOnlineFriend(caName);
    qDebug()<<"flushFriend res.size"<<res.size();
    PDU* respdu = mkPDU(res.size()*32);
    for(int i=0; i<res.size(); i++){
        memcpy(respdu->caMsg+i*32,res[i].toStdString().c_str(),32);
    }
    respdu->uiType = ENMU_MSG_TYPE_FLUSH_FRIEND_RESPOND;
    qDebug()<<"flushFriend";
    return respdu;
}

PDU *MsgHandler::delFriend()
{
    char caCurName[32] = {'\0'};
    memcpy(caCurName,pdu->caData,32);
    char caTarName[32] = {'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    bool ret = OperateDB::getInstance().handleDelFriend(caCurName,caTarName);
    qDebug()<<"delFriend ret"<<ret;
    if(ret){
        PDU* respdu = mkPDU();
        respdu->uiType = ENMU_MSG_TYPE_DEL_FRIEND_RESPOND;
        memcpy(respdu->caData,&ret,sizeof(bool));
        qDebug()<<"delFriend";
        return respdu;
    }
}

PDU* MsgHandler::chat()
{
    char caTarName[32] = {'\0'};
    memcpy(caTarName, pdu->caData+32,32);
    MyTcpServer::getInstance().resand(caTarName,pdu);
    qDebug()<<"Chat";
    return NULL;
}

PDU *MsgHandler::mkdir()
{
    QDir dir;
    bool ret;
    QString strPath = QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData);
    if(dir.exists(strPath)){
        qDebug()<<"创建的文件夹名字已经存在";
        ret = false;
    }
    ret = dir.mkdir(QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData));
    PDU* respdu = mkPDU();
    memcpy(respdu->caData,&ret,sizeof(ret));
    respdu->uiType = ENMU_MSG_TYPE_MKDIR_RESPOND;
    qDebug()<<"mkdir";
    return respdu;
}

PDU *MsgHandler::flushFile()
{
    qDebug()<<"flushFile Path"<<pdu->caMsg;
    QDir dir(pdu->caMsg);
    QFileInfoList fileInfoList = dir.entryInfoList();
    int iFileCount = fileInfoList.size();
    PDU* respdu = mkPDU((iFileCount-2)*sizeof(FileInfo));
    respdu->uiType = ENMU_MSG_TYPE_FLUSH_FILE_RESPOND;
    for(int i =0,j=0; i<iFileCount; i++){
        if(fileInfoList[i].fileName() == "." ||fileInfoList[i].fileName() == ".."){
            continue;
        }
        FileInfo* pFileInfo = (FileInfo*)respdu->caMsg+j++;
        memcpy(pFileInfo->caName,fileInfoList[i].fileName().toStdString().c_str(),32);
        if(fileInfoList[i].isDir()){
            pFileInfo->iType = 0;
        }
        else{
            pFileInfo->iType = 1;
        }
        qDebug()<<"pFileInfo->caName"<<pFileInfo->caName;
    }
    qDebug()<<"flushFile";
    return respdu;
}

PDU *MsgHandler::moveFile()
{
    int srcLen = 0;
    int tarLen = 0;
    memcpy(&srcLen, pdu->caData, sizeof(int));
    memcpy(&tarLen, pdu->caData+sizeof(int), sizeof(int));

    char* pSrcPath = new char[srcLen+1];
    char* pTarPath = new char[tarLen+1];
    memset(pSrcPath, '\0', srcLen+1);
    memset(pTarPath, '\0', tarLen+1);
    memcpy(pSrcPath, pdu->caMsg, srcLen);
    memcpy(pTarPath, pdu->caMsg+srcLen, tarLen);
    qDebug() << "pSrcPath:" << pSrcPath
             << "pTarPath:" << pTarPath;

    PDU* respdu = mkPDU();
    respdu->uiType = ENMU_MSG_TYPE_MOVE_FILE_RESPOND;
    bool ret = QFile::rename(pSrcPath, pTarPath);
    memcpy(respdu->caData, &ret, sizeof(bool));
    delete[] pSrcPath;
    delete[] pTarPath;
    pSrcPath = NULL;
    pTarPath = NULL;
    qDebug()<<"moveFile";
    return respdu;
}

PDU *MsgHandler::delDir()
{
    qDebug()<<"delDir Path"<<pdu->caMsg;
    QDir dir(pdu->caMsg);
    bool ret = dir.removeRecursively();
    PDU* respdu = mkPDU();
    respdu->uiType = ENMU_MSG_TYPE_DEL_DIR_RESPOND;
    memcpy(respdu->caData, &ret ,sizeof(bool));
    qDebug()<<"delDir";
    return respdu;
}

PDU *MsgHandler::delFile()
{
    qDebug()<<"delFile Path"<<pdu->caMsg;
    QDir dir;
    bool ret = dir.remove(pdu->caMsg);
    PDU* respdu = mkPDU();
    respdu->uiType = ENMU_MSG_TYPE_DEL_FILE_RESPOND;
    memcpy(respdu->caData, &ret ,sizeof(bool));
    qDebug()<<"delFile";
    return respdu;
}

PDU *MsgHandler::reNameFile()
{
    int srcLen = 0;
    int tarLen = 0;
    memcpy(&srcLen, pdu->caData, sizeof(int));
    memcpy(&tarLen, pdu->caData+sizeof(int), sizeof(int));

    char* pSrcPath = new char[srcLen+1];
    char* pTarPath = new char[tarLen+1];
    memset(pSrcPath, '\0', srcLen+1);
    memset(pTarPath, '\0', tarLen+1);
    memcpy(pSrcPath, pdu->caMsg, srcLen);
    memcpy(pTarPath, pdu->caMsg+srcLen, tarLen);
    qDebug() << "pSrcPath:" << pSrcPath
             << "pTarPath:" << pTarPath;

    PDU* respdu = mkPDU();
    respdu->uiType = ENMU_MSG_TYPE_RENAME_FILE_RESPOND;
    bool ret = QFile::rename(pSrcPath, pTarPath);
    memcpy(respdu->caData, &ret, sizeof(bool));
    delete[] pSrcPath;
    delete[] pTarPath;
    pSrcPath = NULL;
    pTarPath = NULL;
    qDebug()<<"reNameFile";
    return respdu;
}

PDU *MsgHandler::uploadFile()
{
    m_fReceiveSize = 0;
    char caFileName[32] = {'\0'};
    memcpy(caFileName, pdu->caData, 32);
    memcpy(&m_fUploadFileSize, pdu->caData+32, sizeof(qint64));
    QString strPath = QString("%1/%2").arg(pdu->caMsg).arg(caFileName);
    m_fUploadFile.setFileName(strPath);
    bool ret = m_fUploadFile.open(QIODevice::WriteOnly);
    qDebug()<<"uploadFile ret"<<ret;
    PDU* respdu = mkPDU();
    respdu->uiType = ENMU_MSG_TYPE_UPLOAD_FILE_RESPOND;
    memcpy(respdu->caData, &ret, sizeof(bool));
    qDebug()<<"uploadFile";
    return respdu;
}

PDU *MsgHandler::uploadFileData()
{
    m_fUploadFile.write(pdu->caMsg,pdu->uiMsgLen);
    m_fReceiveSize += pdu->uiMsgLen;
    if(m_fReceiveSize < m_fUploadFileSize){
        return NULL;
    }
    m_fUploadFile.close();
    PDU* respdu = mkPDU();
   respdu->uiType =ENMU_MSG_TYPE_UPLOAD_FILE_DATA_RESPOND;
   bool ret = m_fReceiveSize == m_fUploadFileSize;
   memcpy(respdu->caData, &ret, sizeof(ret));
   qDebug()<<"uploadFileData";
   return respdu;
}

PDU *MsgHandler::shareFile()
{
    char strCurName[32] = {'\0'};
    int friend_num = 0;
    memcpy(strCurName, pdu->caData, 32);
    memcpy(&friend_num, pdu->caData+32, sizeof(int));
    int size = friend_num*32;
    PDU* resendpdu = mkPDU(pdu->uiPDULen - size);
    resendpdu->uiType = pdu->uiType;
    memcpy(resendpdu->caData, strCurName, 32);
    memcpy(resendpdu->caMsg, pdu->caMsg+size, pdu->uiPDULen-size);
    qDebug() << "shareFile friend_num " << friend_num;
    char caRecvName[32] = {'\0'};
    for(int i =0; i<friend_num; i++){
        memcpy(caRecvName, pdu->caMsg+i*32, 32);
        qDebug() << "caRecvName" << caRecvName;
        MyTcpServer::getInstance().resand(caRecvName, resendpdu);
    }
    free(resendpdu);
    resendpdu = NULL;
    PDU* respdu = mkPDU();
    respdu->uiType = ENMU_MSG_TYPE_SHARE_FILE_RESPOND;
    qDebug()<<"shareFile";
    return respdu;
}

PDU *MsgHandler::shareFileAgree()
{
    QString strRecvPath = Server::getInstance().m_strRootPath + "/" + pdu->caData;
    QString strSharePath = pdu->caMsg;
    int index = strSharePath.lastIndexOf('/');
    QString strShareName = strSharePath.right(strSharePath.size() - index -1);
    strRecvPath = strRecvPath + "/" + strShareName;
    QFileInfo fileInfo(strSharePath);
    qDebug() << "strSharePath" << strSharePath << "strRecvPath" << strRecvPath;
    bool ret = true;
    if (fileInfo.isFile()) {
        ret = QFile::copy(strSharePath, strRecvPath);
        qDebug() << "strSharePath ret: " << ret;
    } else if (fileInfo.isDir()) {
        ret = copyDir(strSharePath, strRecvPath);
        qDebug() << "strSharePath ret: " << ret;
    }
    PDU* respdu = mkPDU(0);
    memcpy(respdu->caData, &ret, sizeof(bool));
    respdu->uiType = ENMU_MSG_TYPE_SHARE_FILE_AGREE_RESPOND;
    qDebug()<<"shareFileAgree";
    return respdu;
}

bool MsgHandler::copyDir(QString strSrcDir, QString strDestDir)
{
    QDir dir;
    dir.mkdir(strDestDir);
    dir.setPath(strSrcDir);
    QFileInfoList fileInfoList = dir.entryInfoList();
    bool ret = true;
    QString srcTmp;
    QString destTmp;
    for(int i =0; i<fileInfoList.size(); i++){
        if(fileInfoList[i].isFile()){
            srcTmp = strSrcDir + "/" + fileInfoList[i].fileName();
            destTmp = strDestDir + "/" + fileInfoList[i].fileName();
            if(!QFile::copy(srcTmp, destTmp)){
                ret = false;
            }
        }
        else if(fileInfoList[i].isDir()){
            if(fileInfoList[i].fileName() == QString(".") || fileInfoList[i].fileName() == QString("..")){
            continue;
        }
            srcTmp = strSrcDir + "/" + fileInfoList[i].fileName();
            destTmp = strDestDir + "/" + fileInfoList[i].fileName();
            if(!copyDir(srcTmp, destTmp)){
                ret = false;
            }
        }
    }
    return ret;
}
