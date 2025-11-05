#ifndef RESHANDLER_H
#define RESHANDLER_H

#include "protocol.h"



class ResHandler
{
public:
    ResHandler();
    PDU*pdu;
    void regist();
    void login();
    void findUser();
    void omlineUser();
    void addFirendInit();
    void addFirendResend();
    void addFirendAgree();
    void flushFirend();
    void deleteFriend();
    void chat();
    void mkDir();
    void flushFile();
    void moveFile();
    void uploadFileInit();
    void uploadFile();
    void shareFileResend();
    void shareFileAgree();
};

#endif // RESHANDLER_H
