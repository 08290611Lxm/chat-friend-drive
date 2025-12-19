#include "server.h"
#include "mytcpServer.h"
#include "ui_server.h"
#include<QFile>
#include<QDebug>
#include<QHostAddress>

Server::Server(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Server)
{
    ui->setupUi(this);
    loadConfig();
    MyTcpServer::getInstance().listen(QHostAddress(m_strIP),m_usPort);

}

Server::~Server()
{
    delete ui;
}

void Server::loadConfig(){
    QFile file(":/client.config");
    if(file.open(QIODevice::ReadOnly)){
        QString strData = QString(file.readAll());
        qDebug()<<"strData "<<strData;
       QStringList strList = strData.split("\r\n");
        m_strIP = strList[0];
        m_usPort = strList[1].toUShort();
        m_strRootPath = strList[2];
       qDebug()<<"loadConfig ip "<<m_strIP<<"port "<<m_usPort;
       file.close();
    }
    else{
        qDebug()<<"打不开配置文件";
    }

}

Server &Server::getInstance()
{
    static Server instance;
    return instance;
}

