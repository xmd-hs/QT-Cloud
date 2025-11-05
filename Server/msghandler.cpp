#include "msghandler.h"
#include<string.h>
#include<QDebug>
#include <QDir>
#include "mytcpsocket.h"
#include "mytcpserver.h"
#include "operatedb.h"
#include "protocol.h"
#include "server.h"
MsgHandler::MsgHandler()
{

}

PDU* MsgHandler::regist()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    qDebug()<<"recvMsg caName"<<caName<<"recvMsg caPwd"<<caPwd;
    bool ret=Operatedb::getOperatedb().handleRegit(caName,caPwd);
    if(ret)
    {
        QDir dir;
        dir.mkdir(QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(caName));
        qDebug()<<"regist 创建用户目录"<<QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(caName);
    }
    PDU*respdu=mkPDU();
    qDebug()<<ret;
    respdu->uiType=ENUM_TYPE_REGIST_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    return respdu;
}

PDU* MsgHandler::login(QString& str)
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    char caPwd[32]={'\0'};
    memcpy(caPwd,pdu->caData+32,32);
    qDebug()<<"login caName"<<caName<<"login caPwd"<<caPwd;
    bool ret=Operatedb::getOperatedb().handleLogin(caName,caPwd);
    qDebug()<<"ret"<<ret;
    if(ret)
    {
       str=caName;
    }
    qDebug()<<"strLoginName"<<str;
    respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_LOGIN_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    return respdu;
}

PDU* MsgHandler::findUser()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,pdu->uiTotaLen);
    qDebug()<<"caName"<<caName;
    respdu=mkPDU();
    int ret=Operatedb::getOperatedb().handleHandUser(caName);
    qDebug()<<"ret"<<ret;
    respdu->uiType=ENUM_TYPE_FIND_USER_RESPOND;
    memcpy(respdu->caData,caName,32);
    memcpy(respdu->caData+32,&ret,sizeof(int));
    return respdu;
}

PDU* MsgHandler::onlineUser()
{
    QStringList userList=Operatedb::getOperatedb().handleOnlineUser();
    uint uiMsgLen=userList.size();
    respdu=mkPDU(32*uiMsgLen);
    respdu->uiType=ENUM_TYPE__ONLINE_USER_RESPOND;
    qDebug()<<"userList size"<<userList.size();
    for(int i=0;i<userList.size();i++)
    {
        qDebug()<<"userList[i]"<<userList[i];
        memcpy(respdu->caMsg+32*i,userList[i].toStdString().c_str(),32);
    }
    return respdu;
}

PDU *MsgHandler::addFirendInit()
{
    char caCurName[32]={'\0'};
    char caTarName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    memcpy(caTarName,pdu->caData+32,32);
    qDebug()<<"caCurName"<<caCurName<<"caTarName"<<caTarName;
    bool ret=Operatedb::getOperatedb().handleAddFirend(caCurName,caTarName);
    qDebug()<<"addFirendInit ret"<<ret;
    if(ret==1)
    {
        pdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_RESEND;
        MyTcpServer::getInstance().resend(caTarName,pdu);
        return NULL;
    }
    else
    {
        PDU*respdu=mkPDU();
        memcpy(respdu->caData,&ret,sizeof(int));
        respdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_RESPOND;
        return respdu;
    }
}

PDU* MsgHandler::FirendAgree()
{
    char caCurName[32]={'\0'};
    char caTatName[32]={'\0'};
    memcpy(caCurName,pdu->caData,32);
    memcpy(caTatName,pdu->caData+32,32);
    bool ret=Operatedb::getOperatedb().handleAddFirendagree(caCurName,caTatName);
    qDebug()<<"FirendAgree ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_ADD_FRIEND_AGREE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    MyTcpServer::getInstance().resend(caCurName,respdu);
    return respdu;
}

PDU *MsgHandler::flushFirend()
{
    char strName[32]={'\0'};
    memcpy(strName,pdu->caData,32);
    QStringList list=Operatedb::getOperatedb().handleFlushFirend(strName);
    uint count=list.size();
    PDU*respdu=mkPDU(count*32);
    respdu->uiType=ENUM_TYPE_FLUSH_FRIEND_RESPOND;
    for(uint i=0;i<count;i++)
    {
        qDebug()<<"strName list[i]"<<list[i];
        memcpy(respdu->caMsg+i*32,list[i].toStdString().c_str(),32);
    }
    return respdu;
}

PDU *MsgHandler::deleteFirend()
{
    char strCurName[32]={'\0'};
    char strTarName[32]={'\0'};
    memcpy(strCurName,pdu->caData,32);
    memcpy(strTarName,pdu->caData+32,32);
    bool ret=Operatedb::getOperatedb().handleDelFirend(strCurName,strTarName);
    qDebug()<<"handleDelFirend ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_DELETE_FRIEND_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    return respdu;
}

PDU *MsgHandler::chat()
{
    char caTarName[32]={'\0'};
    memcpy(caTarName,pdu->caData+32,32);
    pdu->uiType=ENUM_TYPE_CHAT_RESEND;
    MyTcpServer::getInstance().resend(caTarName,pdu);
    return NULL;
}

PDU *MsgHandler::mkDir()
{
    QDir dir;
    bool ret=dir.mkdir(QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData));
    qDebug()<<"创建的目录名为 "<<QString("%1/%2").arg(pdu->caMsg).arg(pdu->caData);
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_DIR_FILE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}

PDU *MsgHandler::flushFile()
{
    //使用QDir对象获取指定目录下的文件信息
    QDir dir(pdu->caMsg);
    QFileInfoList fileInfoList= dir.entryInfoList();
    //构建相应pdu，文件信息放入caMsg中
    PDU*respdu=mkPDU((fileInfoList.size()-2)*sizeof(FileInfo));
    respdu->uiType=ENUM_TYPE_FLUSH_FILE_RESPOND;
    //遍历所有文件信息，caMsg转成FileInfo*并偏移，将文件名和类型放入
    for(int i=0,j=0;i<fileInfoList.size();i++)
    {

        QString fileName=fileInfoList[i].fileName();
        if(fileName=="."||fileName=="..")continue;
        //注意指针的偏移是偏移对应类型的字节大小，如int类型的指针+1，相当于移动4个字节
        FileInfo* pFileInfo=(FileInfo*)respdu->caMsg+j++;
        memcpy(pFileInfo->caName,fileName.toStdString().c_str(),32);
        if(fileInfoList[i].isDir())
        {
            pFileInfo->caType=0;
        }
        else
        {
            pFileInfo->caType=1;
        }
        qDebug()<<"fileName"<<pFileInfo->caName<<"caTyfe"<<pFileInfo->caType;
    }
    return respdu;
}

PDU *MsgHandler::moveFile()
{
    int iSrcLen=0;
    int iTarLen=0;
    memcpy(&iSrcLen,pdu->caData,sizeof(int));
    memcpy(&iTarLen,pdu->caData+sizeof (int),sizeof (int));
    char*pSrcPath=new char[iSrcLen+1];
    char*pTarPath=new char[iTarLen+1];
    memset(pSrcPath,'\0',iSrcLen+1);
    memset(pTarPath,'\0',iTarLen+1);
    memcpy(pSrcPath,pdu->caMsg,iSrcLen);
    memcpy(pTarPath,pdu->caMsg+iSrcLen,iTarLen);
    bool ret=QFile::rename(pSrcPath,pTarPath);
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_MV_FILE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    delete [] pSrcPath;
    delete [] pTarPath;
    pSrcPath=NULL;
    pTarPath=NULL;
    return respdu;
}

PDU *MsgHandler::uploadFileInit()
{
    char caFileName[32]={'\0'};
    memcpy(caFileName,pdu->caData,32);
    m_iUploadTotalSize=0;
    m_iUploadReceivedSize=0;
    memcpy(&m_iUploadTotalSize,pdu->caData+32,sizeof(qint64));
    m_fUploadFile.setFileName(QString("%1/%2").arg(pdu->caMsg).arg(caFileName));
    qDebug()<<QString("%1/%2").arg(pdu->caMsg).arg(caFileName);
    bool ret=m_fUploadFile.open(QIODevice::WriteOnly);
    qDebug()<<"uploadFileInit() ret"<<ret;
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_UPLOAD_FILE_INIT_RESPOND;
    memcpy(respdu->caData,&ret,sizeof(bool));
    return respdu;
}

PDU *MsgHandler::uploadFileData()
{
    m_fUploadFile.write(pdu->caMsg,pdu->uiMsgLen);
    m_iUploadReceivedSize+=pdu->uiMsgLen;
    if(m_iUploadReceivedSize<m_iUploadTotalSize)
    {
        return NULL;
    }
    m_fUploadFile.close();
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_UPLOAD_FILE_DATA_RESPOND;
    bool ret=m_iUploadReceivedSize==m_iUploadTotalSize;
    memcpy(respdu->caData,&ret,sizeof(ret));
    return respdu;
}

PDU *MsgHandler::shareFile()
{
    char strCurName[32]={'\0'};
    int iFirendNum=0;
    memcpy(strCurName,pdu->caData,32);
    memcpy(&iFirendNum,pdu->caData+32,sizeof (int));
    int iSize=iFirendNum*32;
    PDU*resendPdu=mkPDU(pdu->uiMsgLen-iSize);
    resendPdu->uiType=ENUM_TYPE_SHARE_FILE_RESPOND;
    memcpy(resendPdu->caData,strCurName,32);
    memcpy(resendPdu->caMsg,pdu->caMsg+iSize,pdu->uiMsgLen-iSize);
    char caFirendName[32]={'\0'};
    for(int i=0;i<iFirendNum;i++)
    {
        memcpy(caFirendName,pdu->caMsg+i*32,32);
        MyTcpServer::getInstance().resend(caFirendName,resendPdu);
    }
    free(resendPdu);
    resendPdu=NULL;
    return NULL;
}

PDU *MsgHandler::shareFileAgree()
{
    QString strRecvPath=QString("%1/%2").arg(Server::getInstance().m_strRootPath).arg(pdu->caData);
    QString strSrcPath=QString(pdu->caMsg);
    int index=strSrcPath.lastIndexOf('/');
    if(index == -1) index = strSrcPath.lastIndexOf('\\');
    QString strFileName=strSrcPath.right(strSrcPath.size()-index-1);
    strRecvPath=strRecvPath+"/"+strFileName;
    bool ret=QFile::copy(strSrcPath,strRecvPath);
    PDU*respdu=mkPDU();
    respdu->uiType=ENUM_TYPE_SHARE_FILE_AGREE_RESPOND;
    memcpy(respdu->caData,&ret,sizeof (bool));
    return respdu;
}
