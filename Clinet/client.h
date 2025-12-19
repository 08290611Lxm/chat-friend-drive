#ifndef CLIENT_H
#define CLIENT_H

#include "protocol.h"
#include "reshandler.h"

#include <QWidget>
#include <QTcpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class Client; }
QT_END_NAMESPACE

class Client : public QWidget
{
    Q_OBJECT

public:
   ~Client();
   QString m_strIP;
   qint16 m_usPort;
   QString m_strRootPath;
   QTcpSocket socket;
   void loadConfig();
   static Client& getInstance();
   void recvMsg();
   QString m_strLoginName;
   void sendMsg(PDU* pdu);
   PDU* readMsg();
   void handMsg(PDU* pdu);
   ResHandler* rh;
   QByteArray buffer;
public slots:
    void showConnect();
private slots:
    void on_regist_PB_clicked();

    void on_login_PB_clicked();

private:
    Ui::Client *ui;
    Client(QWidget *parent = nullptr);
    Client(const Client& instance) = delete;
    Client& operator=(const Client&) = delete;
};
#endif // CLIENT_H

