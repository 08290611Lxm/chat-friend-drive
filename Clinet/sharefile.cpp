#include "client.h"
#include "index.h"
#include "index.h"
#include "sharefile.h"
#include "ui_sharefile.h"

ShareFile::ShareFile(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ShareFile)
{
    ui->setupUi(this);
}

ShareFile::~ShareFile()
{
    delete ui;
}

void ShareFile::updateFriend_LW()
{
    ui->listWidget->clear();
    QListWidget* friendList = Index::getInstance().getFrend()->getFriend_LW();
    for (int i=0; i<friendList->count();i++) {
        QListWidgetItem* pFriendItem = new QListWidgetItem(*friendList->item(i));
        ui->listWidget->addItem(pFriendItem);
   }
}

void ShareFile::on_allSelect_PB_clicked()
{
    for(int i =0; i<ui->listWidget->count(); i++){
        ui->listWidget->item(i)->setSelected(true);
    }
}

void ShareFile::on_cancelSelect_PB_clicked()
{
    for(int i =0; i<ui->listWidget->count(); i++){
        ui->listWidget->item(i)->setSelected(false);
    }
}

void ShareFile::on_ok_PB_clicked()
{
    QString strCurName = Client::getInstance().m_strLoginName;
    QString strCurPath = Index::getInstance().getFile()->m_strCurPath;
    QString strShareName = Index::getInstance().getFile()->m_strShareFileName;
    QString strPath = strCurPath + "/" + strShareName;
    QList<QListWidgetItem*> pItems = ui->listWidget->selectedItems();
    if(pItems.isEmpty()){
        return;
    }

    int friend_num = pItems.size();
    PDU* pdu = mkPDU(strPath.toStdString().size() + pItems.size()*32 +1);
    pdu->uiType = ENMU_MSG_TYPE_SHARE_FILE_REQUEST;
    memcpy(pdu->caData, strCurName.toStdString().c_str(), 32);
    memcpy(pdu->caData+32, &friend_num, sizeof(int));
    for(int i =0; i<friend_num; i++){
        memcpy(pdu->caMsg+i*32, pItems.at(i)->text().toStdString().c_str(), 32);
    }
    memcpy(pdu->caMsg+friend_num*32, strPath.toStdString().c_str(), strPath.toStdString().size());
    qDebug()<<"shareFile";
    Client::getInstance().sendMsg(pdu);
    this->close();
}











