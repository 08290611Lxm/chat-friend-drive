#include "client.h"
#include "friend.h"
#include "protocol.h"
#include "ui_friend.h"

#include <QInputDialog>
#include <QMessageBox>

Friend::Friend(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Friend)
{
    ui->setupUi(this);
    m_pOnline_user = new OnlineUser;
    m_pChat = new Chat;
    flushFriend();
}

Friend::~Friend()
{
    delete ui;
    delete m_pOnline_user;
    delete m_pChat;
}

void Friend::flushFriend()
{
    PDU* pdu = mkPDU();
    pdu->uiType = ENMU_MSG_TYPE_FLUSH_FRIEND_REQUEST;
    memcpy(pdu->caData,Client::getInstance().m_strLoginName.toStdString().c_str(),32);
    qDebug()<<"flushFriend";
    Client::getInstance().sendMsg(pdu);
}

void Friend::updateFriendList(QStringList friendList)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(friendList);
}

QListWidget *Friend::getFriend_LW()
{
    return ui->listWidget;
}

void Friend::on_findUser_PB_clicked()
{
   QString strName =  QInputDialog::getText(this,"查找用户","用户名");
   if(strName.isEmpty()){
       return;
   }
   if(strName.toStdWString().size() == 0 || strName.toStdWString().size() > 32){
       QMessageBox::information(this,"提示","用户名长度非法");
       return;
   }
   PDU* pdu = mkPDU();
   pdu->uiType = ENMU_MSG_TYPE_FIND_USER_REQUEST;
   memcpy(pdu->caData,strName.toStdString().c_str(),32);
   qDebug()<<"要查找的用户"<<pdu->caData;
   qDebug()<<"findUser";
   Client::getInstance().sendMsg(pdu);
}

void Friend::on_online_PB_clicked()
{
    if(m_pOnline_user->isHidden()){
        m_pOnline_user->show();
    PDU* pdu = mkPDU();
    pdu->uiType = ENMU_MSG_TYPE_ONLINE_USER_REQUEST;
    qDebug()<<"onlineUser";
    Client::getInstance().sendMsg(pdu);
    }
}

void Friend::on_flushFriend_PB_clicked()
{
    flushFriend();
}

void Friend::on_delFriend_PB_clicked()
{
     QListWidgetItem* pItem = ui->listWidget->currentItem();
     if(!pItem){
         return;
     }
     QString strDelName = pItem->text();
     int ret = QMessageBox::question(this,"提示",QString("是否要删除好友%1").arg(strDelName));
     if(ret != QMessageBox::Yes){
         return;
     }
     PDU* pdu = mkPDU();
     pdu->uiType = ENMU_MSG_TYPE_DEL_FRIEND_REQUEST;
     memcpy(pdu->caData,Client::getInstance().m_strLoginName.toStdString().c_str(),32);
     memcpy(pdu->caData+32,strDelName.toStdString().c_str(),32);
     Client::getInstance().sendMsg(pdu);
}

void Friend::on_chat_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if(!pItem){
        return;
    }
    m_pChat->setWindowTitle(pItem->text());
    m_pChat->strChatName = pItem->text();
    if(m_pChat->isHidden()){
        m_pChat->show();
    }
}
