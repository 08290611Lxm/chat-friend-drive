#include "client.h"
#include "index.h"
#include "protocol.h"
#include "ui_client.h"
#include<QFile>
#include<QDebug>
#include <QHostAddress>
#include <QMessageBox>

Client::Client(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Client)
{
    ui->setupUi(this);
    loadConfig();
    socket.connectToHost(QHostAddress(m_strIP),m_usPort);
    connect(&socket,&QTcpSocket::connected,this,&Client::showConnect);
    connect(&socket,&QTcpSocket::readyRead,this,&Client::recvMsg);
    rh = new ResHandler;
}

Client::~Client()
{
    delete ui;
    delete rh;
}



void Client::loadConfig(){
    QFile file(":/client.config");
    if(file.open(QIODevice::ReadOnly)){
       QString strData = QString(file.readAll());
       qDebug()<<"strLsit"<<strData;
       QStringList strList = strData.split("\r\n");
       m_strIP = strList[0];
       m_usPort = strList[1].toUShort();
       m_strRootPath = strList[2];
       qDebug()<< "strIP "<<m_strIP<<"Port"<<m_usPort;
       file.close();
    }
    else{
        qDebug() <<"loadconfig 打不开配置文件";
    }
}

void Client::showConnect()
{
    qDebug()<<"连接服务器成功";
}


Client& Client::getInstance()
{
    static Client instance;
    return instance;
}

void Client::recvMsg()
{
    //定义buffer成员变量，全部未处理的数据
    qDebug() << "recvMsg 接收消息长度" << socket.bytesAvailable();
    QByteArray data = socket.readAll();
    buffer.append(data);
    while (buffer.size() >= int(sizeof(PDU))) {
        PDU* pdu = (PDU*)buffer.data();
        if (buffer.size() < int(pdu->uiPDULen)) {
            break;
        }
        handMsg(pdu);
        buffer.remove(0, pdu->uiPDULen);
    }
//    PDU* pdu = readMsg();
//    handMsg(pdu);
}



void Client::sendMsg(PDU *pdu)
{
    socket.write((char*)pdu,pdu->uiPDULen);
    qDebug()<<"send msg pdu->uiPDULen" <<pdu->uiPDULen
            <<"pdu->uiMsgLen" <<pdu->uiMsgLen
            <<"pdu->uiType" <<pdu->uiType
            <<"pdu->caData" <<pdu->caData
            <<"pdu->caData+32"<<pdu->caData+32
            <<"pdu->caMsg" <<pdu->caMsg;
    free(pdu);
    pdu = NULL;
}

PDU* Client::readMsg()
{
    qDebug()<<"recvMsg 接收到的消息长度"<<socket.bytesAvailable();
    uint uiPDULen= 0;
    socket.read((char*)&uiPDULen,sizeof(uint));
    uint uiMsgLen = uiPDULen - sizeof(PDU);
    PDU* pdu = mkPDU(uiMsgLen);
    socket.read((char*)pdu+sizeof(uint),uiPDULen - sizeof(uint));
    qDebug() << "recvMsg pdu->uiPDULen" << pdu->uiPDULen
                 << "pdu->uiMsgLen" << pdu->uiMsgLen
                 << "pdu->uiType" << pdu->uiType
                 << "pdu->caData" << pdu->caData
                 << "pdu->caData+32" << pdu->caData+32
                 << "pdu->caMsg" << pdu->caMsg;
    return pdu;
}

void Client::handMsg(PDU* pdu)
{
    if(pdu == NULL){
        return;
    }
    qDebug() << "handMsg pdu->uiPDULen" << pdu->uiPDULen
                 << "pdu->uiMsgLen" << pdu->uiMsgLen
                 << "pdu->uiType" << pdu->uiType
                 << "pdu->caData" << pdu->caData
                 << "pdu->caData+32" << pdu->caData+32
                 << "pdu->caMsg" << pdu->caMsg;
    rh->pdu = pdu;
    switch(pdu->uiType){
    case ENMU_MSG_TYPE_REGIST_RESPOND:{
       rh->regist();
        break;
    }
    case ENMU_MSG_TYPE_LOGIN_RESPOND:{
        rh->login();
        break;
    }
    case ENMU_MSG_TYPE_FIND_USER_RESPOND:{
        rh->findUser();
        break;
    }
    case ENMU_MSG_TYPE_ONLINE_USER_RESPOND:{
        rh->onlineUser();
        break;
    }
    case ENMU_MSG_TYPE_ADD_FRIEND_RESPOND:{
        rh->addFriend();
        break;
    }
    case ENMU_MSG_TYPE_ADD_FRIEND_REQUEST:{
        rh->addFriendResend();
        break;
    }
    case ENMU_MSG_TYPE_ADD_FRIEND_AGREE_RESPOND:{
        rh->addFriendAgree();
        break;
    }
    case ENMU_MSG_TYPE_FLUSH_FRIEND_RESPOND:{
        rh->flushFriend();
        break;
    }
    case ENMU_MSG_TYPE_DEL_FRIEND_RESPOND:{
        rh->delFriend();
        break;
    }
    case  ENMU_MSG_TYPE_CHAT_REQUEST:{
        rh->chat();
        break;
    }
    case  ENMU_MSG_TYPE_MKDIR_RESPOND:{
        rh->mkdir();
        break;
    }
    case ENMU_MSG_TYPE_FLUSH_FILE_RESPOND:{
        rh->flushFile();
        break;
    }
    case ENMU_MSG_TYPE_MOVE_FILE_RESPOND:{
        rh->moveFile();
        break;
    }
    case ENMU_MSG_TYPE_DEL_DIR_RESPOND:{
        rh->delDir();
        break;
    }
    case ENMU_MSG_TYPE_DEL_FILE_RESPOND:{
        rh->delFile();
        break;
    }
    case ENMU_MSG_TYPE_RENAME_FILE_RESPOND:{
        rh->reNameFile();
        break;
    }
    case  ENMU_MSG_TYPE_UPLOAD_FILE_RESPOND:{
        rh->uploadFile();
        break;
    }
    case  ENMU_MSG_TYPE_UPLOAD_FILE_DATA_RESPOND:{
        rh->uploadFileData();
        break;
    }
    case  ENMU_MSG_TYPE_SHARE_FILE_RESPOND:{
        rh->shareFile();
        break;
    }
    case  ENMU_MSG_TYPE_SHARE_FILE_REQUEST:{
        rh->shareFileRequest();
        break;
    }
    case  ENMU_MSG_TYPE_SHARE_FILE_AGREE_RESPOND:{
        rh->shareFileAgree();
        break;
    }
    default:

        break;
    }
}


void Client::on_regist_PB_clicked()
{
    QString strName = ui->name_LE->text();
    QString strPwd = ui->pwd_LE->text();
    if(strName.isEmpty() || strName.toStdString().size()>32){
        QMessageBox::information(this,"提示","用户名长度非法");
        return;
    }
    if(strPwd.isEmpty() || strPwd.toStdString().size()>32){
        QMessageBox::information(this,"提示","密码长度非法");
        return;
    }
    PDU* pdu = mkPDU();
    pdu->uiType = ENMU_MSG_TYPE_REGIST_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strPwd.toStdString().c_str(),32);
    qDebug()<<"regist";
    sendMsg(pdu);
}

void Client::on_login_PB_clicked()
{
    QString strName = ui->name_LE->text();
    QString strPwd = ui->pwd_LE->text();
    if(strName.isEmpty() || strName.toStdString().size()>32){
        QMessageBox::information(this,"提示","用户名长度非法");
        return;
    }
    if(strPwd.isEmpty() || strPwd.toStdString().size()>32){
        QMessageBox::information(this,"提示","密码长度非法");
        return;
    }
    m_strLoginName = strName;
    PDU* pdu = mkPDU();
    pdu->uiType = ENMU_MSG_TYPE_LOGIN_REQUEST;
    memcpy(pdu->caData,strName.toStdString().c_str(),32);
    memcpy(pdu->caData+32,strPwd.toStdString().c_str(),32);
    qDebug()<<"login";
    sendMsg(pdu);
}
