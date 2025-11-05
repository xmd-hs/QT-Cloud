#ifndef MSGHANDLER_H
#define MSGHANDLER_H

#include "protocol.h"

#include <QFile>
#include <QString>



class MsgHandler
{
public:
    MsgHandler();
    PDU*pdu;
    PDU*respdu;
    QFile m_fUploadFile;//上传的文件名
    qint64 m_iUploadTotalSize;//需要上传的文件大小
    qint64 m_iUploadReceivedSize;//上传过程中已经接收到的数据字节数
    PDU* regist();
    PDU* login(QString& str);
    PDU* findUser();
    PDU* onlineUser();
    PDU* addFirendInit();
    PDU* FirendAgree();
    PDU* flushFirend();
    PDU* deleteFirend();
    PDU* chat();
    PDU* mkDir();
    PDU* flushFile();
    PDU* moveFile();
    PDU* uploadFileInit();
    PDU* uploadFileData();
    PDU* shareFile();
    PDU* shareFileAgree();
};

#endif // MSGHANDLER_H
