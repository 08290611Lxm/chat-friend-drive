#include "clienttask.h"
#include "mytcpserver.h"

MyTcpServer& MyTcpServer::getInstance(){
    static MyTcpServer instance;
    return instance;
}

void MyTcpServer::incomingConnection(qintptr handle)
{
    qDebug() << "新客户端连接";
    MyTcpSocket* pSocket = new MyTcpSocket;
    pSocket->setSocketDescriptor(handle);
    m_tcpSocketList.append(pSocket);

    ClientTask* task = new ClientTask(pSocket);
    threadPool.start(task);
}


void MyTcpServer::deleteSocket(MyTcpSocket *mysocket)
{
    m_tcpSocketList.removeOne(mysocket);//把socket从链表删除
    mysocket->deleteLater();//延迟释放
    mysocket = NULL;
}

void MyTcpServer::resand(char* strName, PDU *pdu)
{
    if(strName == NULL ||pdu == NULL){
        return;
    }
    for(int i =0; i<m_tcpSocketList.size();i++){
        if((QString)strName == m_tcpSocketList[i]->m_strLoginName){
            m_tcpSocketList[i]->write((char*)pdu,pdu->uiPDULen);
        }
    }
}

MyTcpServer::MyTcpServer()
{
    threadPool.setMaxThreadCount(8);
}



