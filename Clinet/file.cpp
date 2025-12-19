#include "client.h"
#include "file.h"
#include "ui_file.h"
#include "uploader.h"

#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>

File::File(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::File)
{
    ui->setupUi(this);
    m_strUserPath = QString("%1/%2").arg(Client::getInstance().m_strRootPath).arg(Client::getInstance().m_strLoginName);
    m_strCurPath = m_strUserPath;
    flushFile();
    m_pShareFile= new ShareFile;
   }
File::~File()
{
    delete ui;
    delete m_pShareFile;
}

void File::flushFile()
{
    PDU* pdu = mkPDU(m_strCurPath.toStdString().size()+1);
    pdu->uiType = ENMU_MSG_TYPE_FLUSH_FILE_REQUEST;
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    qDebug()<<"flushFile";
    Client::getInstance().sendMsg(pdu);
}

void File::updateFileList(QList<FileInfo *> pFileList)
{
    foreach(FileInfo* pFileInfo, m_pFileList){
        delete pFileInfo;
    }
    m_pFileList = pFileList;
    ui->listWidget->clear();
    foreach(FileInfo* pFileInfo,pFileList){
        QListWidgetItem* pItem = new QListWidgetItem;
        if(pFileInfo->iType == 0){
            pItem->setIcon(QIcon(QPixmap(":/dir.png")));
        }
        else{
            pItem->setIcon(QIcon(QPixmap(":/file.png")));
        }
        pItem->setText(pFileInfo->caName);
        ui->listWidget->addItem(pItem);
    }
}

void File::uploadFile()
{
    Uploader* uploader = new Uploader(m_strUploadFilePath);
    connect(uploader, &Uploader::errorMsgBox, this, &File::uploadError);
    connect(uploader, &Uploader::uploadPDU, &Client::getInstance(), &Client::sendMsg);
    uploader->start();

//    QFile file(m_strUploadFilePath);
//     if(!file.open(QIODevice::ReadOnly)){
//         QMessageBox::warning(this,"提示","打开文件失败");
//         return ;
//     }
//     PDU* pdu = mkPDU(4096);
//     pdu->uiType = ENMU_MSG_TYPE_UPLOAD_FILE_DATA_REQUEST;
//     while(1){
//         int ret = file.read(pdu->caMsg, 4096);
//         if(ret == 0){
//             return;
//         }
//         if(ret < 0){
//             QMessageBox::warning(this,"上传文件","读取文件失败");
//             return;
//         }
//         pdu->uiMsgLen = ret;
//         pdu->uiPDULen = ret + sizeof(PDU);
//         Client::getInstance().socket.write((char*) pdu, pdu->uiPDULen);
//     }
//     file.close();
//     free(pdu);
    //     pdu = NULL;
}

void File::uploadError(QString strError)
{
    QMessageBox::warning(this, "提示", strError);
}

void File::on_mkDir_PB_clicked()
{
    QString strNewDir = QInputDialog::getText(this,"提示","新建文件夹名");
    if(strNewDir.isEmpty()){
        return;
    }
    if(strNewDir.toStdString().size() == 0 || strNewDir.toStdString().size() > 32){
        QMessageBox::information(this,"提示","文件夹名字长度非法");
        return;
    }
    PDU* pdu =  mkPDU(m_strCurPath.toStdString().size()+1);
    pdu->uiType = ENMU_MSG_TYPE_MKDIR_REQUEST;
    memcpy(pdu->caData,strNewDir.toStdString().c_str(),32);
    memcpy(pdu->caMsg,m_strCurPath.toStdString().c_str(),m_strCurPath.toStdString().size());
    qDebug()<<"mkdir";
    Client::getInstance().sendMsg(pdu);
}

void File::on_flushFile_PB_clicked()
{
    flushFile();
}

void File::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    foreach(FileInfo* pFileinfo, m_pFileList){
        if(item->text() == pFileinfo->caName && pFileinfo->iType != 0){
            return;
        }
    }
    m_strCurPath = m_strCurPath + "/" + item->text();
    flushFile();
}

void File::on_return_PB_clicked()
{
    if(m_strCurPath == m_strUserPath){
        return;
    }
    int index = m_strCurPath.lastIndexOf('/');
    m_strCurPath.remove(index, m_strCurPath.size()-index);
    flushFile();
}

void File::on_mvFile_PB_clicked()
{
    if(ui->mvFile_PB->text() == "移动文件"){
        QListWidgetItem* pItem = ui->listWidget->currentItem();
        if(pItem == NULL){
            return;
        }
        QMessageBox::information(this,"移动文件","请选择要移动的目录");
        m_strMvPath = m_strCurPath;
        m_strMvName = pItem->text();
        ui->mvFile_PB->setText("确认/取消");
        return;
    }
    //点击 确认/取消 时的逻辑，修改按钮文字
    ui->mvFile_PB->setText("移动文件");
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    QString strTarPath;
    if(pItem == NULL){
        strTarPath = m_strCurPath;
    }
    else{
        strTarPath = m_strCurPath + "/" + pItem->text();
        foreach(FileInfo* pFileInfo, m_pFileList){
            if(pItem->text() == pFileInfo->caName && pFileInfo->iType != 0){
                strTarPath = m_strCurPath;
                break;
            }
        }
    }
    int ret = QMessageBox::information(this,"移动文件",QString("是否要移动到\n%1").arg(strTarPath),"确认","取消");
    if(ret != 0){
        return;
    }
    QString strSrtPath = m_strMvPath + "/" + m_strMvName;
    strTarPath = strTarPath + "/" + m_strMvName;
    int iSrcPathLen = strSrtPath.toStdString().size();
    int iTarPathLen = strTarPath.toStdString().size();
    qDebug()<<"moveFileLen";
    qDebug() << "iSrcPathLen" << iSrcPathLen << "iTarPathLen" << iTarPathLen;
    PDU* pdu = mkPDU(iSrcPathLen + iTarPathLen +1);
    pdu->uiType = ENMU_MSG_TYPE_MOVE_FILE_REQUEST;
    memcpy(pdu->caData,&iSrcPathLen,sizeof(int));
    memcpy(pdu->caData+sizeof(int),&iTarPathLen,sizeof(int));
    memcpy(pdu->caMsg,strSrtPath.toStdString().c_str(),iSrcPathLen);
    memcpy(pdu->caMsg+iSrcPathLen, strTarPath.toStdString().c_str(), iTarPathLen);
    qDebug()<<"moveFile";
    Client::getInstance().sendMsg(pdu);
}

void File::on_delDir_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if(pItem == NULL){
        return;
    }
    foreach(FileInfo* pFileInfo, m_pFileList){
        if(pItem->text() == pFileInfo->caName && pFileInfo->iType != 0){
            QMessageBox::information(this,"提示","这不是文件夹");
            return;
        }
    }
    QString strDelPath = m_strCurPath + "/" + pItem->text();
    int ret = QMessageBox::information(this,"提示",QString("确定要删除%1").arg(strDelPath),"确认","取消");
    if(ret != 0){
        return;
    }
    int iSize = strDelPath.toStdString().size();
    PDU* pdu = mkPDU(iSize+1);
    pdu->uiType = ENMU_MSG_TYPE_DEL_DIR_REQUEST;
    memcpy(pdu->caMsg,strDelPath.toStdString().c_str(),iSize);
    qDebug()<<"delDir";
    Client::getInstance().sendMsg(pdu);
}

void File::on_delFile_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if(pItem == NULL){
        return;
    }
    foreach(FileInfo* pFileInfo, m_pFileList){
        if(pItem->text() == pFileInfo->caName && pFileInfo->iType != 1){
            QMessageBox::information(this,"提示","这不是文件");
            return;
        }
    }
    QString strDelPath = m_strCurPath + "/" + pItem->text();
    int ret = QMessageBox::information(this,"提示",QString("确定要删除%1").arg(strDelPath),"确认","取消");
    if(ret != 0){
        return;
    }
    int iSize = strDelPath.toStdString().size();
    PDU* pdu = mkPDU(iSize+1);
    pdu->uiType = ENMU_MSG_TYPE_DEL_FILE_REQUEST;
    memcpy(pdu->caMsg,strDelPath.toStdString().c_str(),iSize);
    qDebug()<<"delFile";
    Client::getInstance().sendMsg(pdu);
}

void File::on_renameFile_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if(pItem == NULL){
        return;
    }
    QString strSrtPath = m_strCurPath + "/" + pItem->text();
    QString strNewName = QInputDialog::getText(this,"提示","新文件名");
    if(strNewName.isEmpty()){
        return;
    }
    if(strNewName.toStdString().size() == 0 || strNewName.toStdString().size() > 32){
        QMessageBox::information(this,"提示","文件夹名字长度非法");
        return;
    }
    QString strTarPath = m_strCurPath + "/" + strNewName;
    int iSrcPathLen = strSrtPath.toStdString().size();
    int iTarPathLen = strTarPath.toStdString().size();
    qDebug()<<"reNameFileLen";
    qDebug() << "iSrcPathLen" << iSrcPathLen << "iTarPathLen" << iTarPathLen;
    PDU* pdu = mkPDU(iSrcPathLen + iTarPathLen +1);
    pdu->uiType = ENMU_MSG_TYPE_RENAME_FILE_REQUEST;
    memcpy(pdu->caData,&iSrcPathLen,sizeof(int));
    memcpy(pdu->caData+sizeof(int),&iTarPathLen,sizeof(int));
    memcpy(pdu->caMsg,strSrtPath.toStdString().c_str(),iSrcPathLen);
    memcpy(pdu->caMsg+iSrcPathLen, strTarPath.toStdString().c_str(), iTarPathLen);
    qDebug()<<"reNameFile";
    Client::getInstance().sendMsg(pdu);
}

void File::on_uploadFile_PB_clicked()
{
   m_strUploadFilePath = QFileDialog::getOpenFileName();
   if(m_strUploadFilePath.isEmpty()){
       return;
   }
   qDebug() << "m_strUploadFilePath" << m_strUploadFilePath;
   int index = m_strUploadFilePath.lastIndexOf("/");
   QString strFileName = m_strUploadFilePath.right(m_strUploadFilePath.size() - index - 1);
   qDebug() << "strFileName" << strFileName;
   QFile file(m_strUploadFilePath);
   qint64 iFileSize = file.size();
   PDU* pdu = mkPDU(m_strCurPath.toStdString().size());
   pdu->uiType = ENMU_MSG_TYPE_UPLOAD_FILE_REQUEST;
   memcpy(pdu->caData, strFileName.toStdString().c_str(), 32);
   memcpy(pdu->caData+32, &iFileSize, sizeof(qint64));
   memcpy(pdu->caMsg, m_strCurPath.toStdString().c_str(), m_strCurPath.toStdString().size());
   qDebug()<<"uploadFile";
   Client::getInstance().sendMsg(pdu);

}

void File::on_shareFile_PB_clicked()
{
    QListWidgetItem* pItem = ui->listWidget->currentItem();
    if(pItem == NULL){
        return;
    }
    m_strShareFileName = pItem->text();
    m_pShareFile->updateFriend_LW();
    m_pShareFile->show();
    }
