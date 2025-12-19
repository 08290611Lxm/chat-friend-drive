#include "mytcpserver.h"
#include "mytcpsocket.h"
#include "operatedb.h"
#include "protocol.h"

MyTcpSocket::MyTcpSocket()
{
//    connect(this,&QTcpSocket::readyRead,this,&MyTcpSocket::recvMsg);
//    connect(this,&QTcpSocket::disconnected,this,&MyTcpSocket::clientOffline);
    mh = new MsgHandler;
}

MyTcpSocket::~MyTcpSocket()
{
    delete mh;
}

void MyTcpSocket::sendMsg(PDU *pdu)
{
    if(pdu == NULL){
        return;
    }
    this->write((char*) pdu,pdu->uiPDULen);
    qDebug()<<"send respdu->uiPDULen" <<pdu->uiPDULen
            <<"respdu->uiMsgLen" <<pdu->uiMsgLen
            <<"respdu->uiType" <<pdu->uiType
            <<"respdu->caData" <<pdu->caData
            <<"respdu->caData+32"<<pdu->caData+32
            <<"respdu->caMsg" <<pdu->caMsg;
    free(pdu);
    pdu = NULL;
}

PDU *MyTcpSocket::readMsg()
{
    qDebug()<<"recvMsg 接收到的消息长度"<<this->bytesAvailable();
    uint uiPDULen = 0;
    this->read((char*)&uiPDULen,sizeof(uint));
    uint uiMsgLen = uiPDULen - sizeof(PDU);
    PDU* pdu = mkPDU(uiMsgLen);
    this->read((char*)pdu+sizeof(uint),uiPDULen-sizeof(uint));
    qDebug()<<"recvMsg pdu->uiPDULen" <<pdu->uiPDULen
            <<"pdu->uiMsgLen" <<pdu->uiMsgLen
            <<"pdu->uiType" <<pdu->uiType
            <<"pdu->caData" <<pdu->caData
            <<"pdu->caData+32"<<pdu->caData+32
            <<"pdu->caMsg" <<pdu->caMsg;
    return pdu;
}

PDU *MyTcpSocket::handleMsg(PDU *pdu)
{
    if(pdu == NULL){
        return NULL;
    }
    qDebug()<<"handleMsg pdu->uiPDULen" <<pdu->uiPDULen
            <<"pdu->uiMsgLen" <<pdu->uiMsgLen
            <<"pdu->uiType" <<pdu->uiType
            <<"pdu->caData" <<pdu->caData
            <<"pdu->caData+32"<<pdu->caData+32
            <<"pdu->caMsg" <<pdu->caMsg;
    PDU* respdu = NULL;
    mh->pdu = pdu;
    switch(pdu->uiType){
    case ENMU_MSG_TYPE_REGIST_REQUEST:{
        respdu = mh->regist();
        break;
    }
    case ENMU_MSG_TYPE_LOGIN_REQUEST:{
        respdu = mh->login(m_strLoginName);
        break;
    }
    case ENMU_MSG_TYPE_FIND_USER_REQUEST:{
        respdu = mh->findUser();
        break;
    }
    case ENMU_MSG_TYPE_ONLINE_USER_REQUEST:{
        respdu = mh->onlineUSer();
        break;
    }
    case ENMU_MSG_TYPE_ADD_FRIEND_REQUEST:{
        respdu = mh->addFriend();
        break;
    }
    case ENMU_MSG_TYPE_ADD_FRIEND_AGREE_REQUEST:{
        respdu = mh->addFriendAgree();
        break;
    }
    case ENMU_MSG_TYPE_FLUSH_FRIEND_REQUEST:{
        respdu = mh->flushFriend();
        break;
    }
    case ENMU_MSG_TYPE_DEL_FRIEND_REQUEST:{
        respdu = mh->delFriend();
        break;
    }
    case ENMU_MSG_TYPE_CHAT_REQUEST:{
        respdu = mh->chat();
        break;
    }
    case ENMU_MSG_TYPE_MKDIR_REQUEST:{
        respdu = mh->mkdir();
        break;
    }
    case ENMU_MSG_TYPE_FLUSH_FILE_REQUEST:{
        respdu = mh->flushFile();
        break;
    }
    case ENMU_MSG_TYPE_MOVE_FILE_REQUEST:{
        respdu = mh->moveFile();
        break;
    }
    case ENMU_MSG_TYPE_DEL_DIR_REQUEST:{
        respdu = mh->delDir();
        break;
    }
    case ENMU_MSG_TYPE_DEL_FILE_REQUEST:{
        respdu = mh->delFile();
        break;
    }
    case ENMU_MSG_TYPE_RENAME_FILE_REQUEST:{
        respdu = mh->reNameFile();
        break;
    }
    case ENMU_MSG_TYPE_UPLOAD_FILE_REQUEST:{
        respdu = mh->uploadFile();
        break;
    }
    case ENMU_MSG_TYPE_UPLOAD_FILE_DATA_REQUEST:{
        respdu = mh->uploadFileData();
        break;
    }
    case ENMU_MSG_TYPE_SHARE_FILE_REQUEST:{
        respdu = mh->shareFile();
        break;
    }
    case ENMU_MSG_TYPE_SHARE_FILE_AGREE_REQUEST:{
        respdu = mh->shareFileAgree();
        break;
    }
    default:

       break;
    }

    return respdu;
}

void MyTcpSocket::recvMsg()
{
    //定义buffer成员变量，全部未处理的数据
    qDebug() << "recvMsg 接收消息长度" << this->bytesAvailable();
    QByteArray data = this->readAll();
    buffer.append(data);
    while (buffer.size() >= int(sizeof(PDU))) {
        PDU* pdu = (PDU*)buffer.data();
        if (buffer.size() < int(pdu->uiPDULen)) {
            break;
        }
        PDU* respdu = handleMsg(pdu);
        sendMsg(respdu);
        buffer.remove(0, pdu->uiPDULen);
    }
//    PDU* pdu = readMsg();
//    PDU* respdu = handleMsg(pdu);
//    sendMsg(respdu);
}


void MyTcpSocket::clientOffline()
{
    OperateDB::getInstance().handeOffline(m_strLoginName.toStdString().c_str());
    MyTcpServer::getInstance().deleteSocket(this);
}
