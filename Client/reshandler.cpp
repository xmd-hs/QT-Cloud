#include "reshandler.h"
#include <qmessagebox.h>
#include<string.h>
#include "client.h"
#include "index.h"
ResHandler::ResHandler()
{

}

void ResHandler::regist()
{
    bool q;
    memcpy(&q,pdu->caData,sizeof(bool));
    if(q)
    {
        //qDebug()<<"新用户添加成功！";
        QMessageBox::information(&Client::getInstance(),"提示","注册成功");
    }
    else
    {
        //qDebug()<<"添加失败";
        QMessageBox::information(&Client::getInstance(),"提示","注册失败");
    }

}

void ResHandler::login()
{
    bool q;
    memcpy(&q,pdu->caData,sizeof (bool));
    if(q)
    {
        qDebug()<<"登录成功！"<<q;
        //QMessageBox::information(this,"提示","登录成功");
        Client::getInstance(). hide();
        Index::getInstance().show();
    }
    else
    {
        qDebug()<<"登录失败"<<q;
        QMessageBox::information(&Client::getInstance(),"提示","登录失败");
    }
}

void ResHandler::findUser()
{
    char caName[32]={'\0'};
    memcpy(caName,pdu->caData,32);
    int q;
    memcpy(&q,pdu->caData+32,sizeof (int));
    if(q==-1)
    {
        qDebug()<<"该用户不存在！"<<q;
        QMessageBox::information(&Index::getInstance(),"提示",QString("用户%1不存在！").arg(caName));
    }
    else if(q==0)
    {
        qDebug()<<"该用户离线！"<<q;
        QMessageBox::information(&Index::getInstance(),"提示",QString("用户%1离线").arg(caName));
    }
    else if(q==1)
    {
        qDebug()<<"该用户在线！"<<q;
        int ret=QMessageBox::information(&Index::getInstance(),"提示",QString("用户%1在线").arg(caName),"添加好友","取消");
        if(ret==0)
        {
            QString strCurName=Client::getInstance().strLoginName;
            QString strTarName=caName;
            PDU*pdu=mkPDU();
            pdu->uiType=ENUM_TYPE_ADD_FRIEND_INIT_REQUEST;
            qDebug()<<"strCurName"<<strCurName<<"strTarName"<<strTarName;
            memcpy(pdu->caData,strCurName.toStdString().c_str(),32);
            memcpy(pdu->caData+32,strTarName.toStdString().c_str(),32);
            qDebug()<<"9 pdu->caData"<<pdu->caData<<"9 pdu->caData+32"<<pdu->caData+32;
            Client::getInstance().sendMsg(pdu);
        }
    }
}

void ResHandler::omlineUser()
{
    QStringList list;
    char emp[32]={'\0'};
    uint MsgLen=pdu->uiMsgLen;
    for(int i=0;i<(int)MsgLen/32;i++)
    {
        memcpy(emp,pdu->caMsg+32*i,32);
        list.append(emp);
    }
    Index::getInstance().getFirend()->m_onlineuser->updateOnlineUser(list);
}

void ResHandler::addFirendInit()
{
    int q;
    memcpy(&q,pdu->caData,sizeof (int));
    qDebug()<<"addFirendInit q"<<q;
    if(q==0)
    {
        qDebug()<<"该用户离线！"<<q;
        QMessageBox::information(&Index::getInstance(),"提示","该用户离线");
    }
    else if(q==-1)
    {
        qDebug()<<"添加用户失败！：内部错误！"<<q;
        QMessageBox::information(&Index::getInstance(),"提示","添加用户失败！：内部错误");
    }
    else if(q==-2)
    {
        qDebug()<<"对方已经是你的好友！"<<q;
        QMessageBox::information(&Index::getInstance(),"提示","对方已经是你的好友");
    }
}

void ResHandler::addFirendResend()
{
    char caName[32]={'\0'};
    memcpy(caName,this->pdu->caData,32);
    int q=QMessageBox::question(&Index::getInstance(),"提示",QString("是否同意%1的好友申请？").arg(caName));
    if(q!=QMessageBox::Yes)
    {
        return ;
    }
    PDU*respdu=mkPDU();
    memcpy(respdu->caData,pdu->caData,64);
    respdu->uiType=ENUM_TYPE_ADD_FRIEND_AGREE_REQUEST;
    Client::getInstance().sendMsg(respdu);
}

void ResHandler::addFirendAgree()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        QMessageBox::information(&Index::getInstance(),"提示","添加好友成功");
        Index::getInstance().getFirend()->flushFirend();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","添加好友失败");
    }
}

void ResHandler::flushFirend()
{
    QStringList friendList;
    int size=pdu->uiMsgLen/32;
    char strTemp[32];
    for(int i=0;i<size;i++)
    {
        memcpy(strTemp,pdu->caMsg+32*i,32);
        qDebug()<<"strTemp"<<strTemp;
        friendList.append(strTemp);
    }
    Index::getInstance().getFirend()->updateFirendLW(friendList);
}

void ResHandler::deleteFriend()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof (bool));
    if(ret)
    {
        //QMessageBox::information(&Client::getInstance(),"提示","删除好友成功");
        Index::getInstance().getFirend()->flushFirend();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","删除好友失败");
    }
}

void ResHandler::chat()
{
    char caChatName[32]={'\0'};
    memcpy(caChatName,pdu->caData,32);
    Chat* c =Index::getInstance().getFirend()->m_pChat;
    if(c->isHidden())
    {
        c->show();
    }
    c->updateShow_TE(QString("%1：%2").arg(caChatName).arg(pdu->caMsg));
    c->m_strChatName=caChatName;
}

void ResHandler::mkDir()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret)
    {
        //QMessageBox::information(&Index::getInstance(),"提示","创建文件夹成功");
        Index::getInstance().getFile()->flushFile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","创建文件夹失败");
    }

}

void ResHandler::flushFile()
{
    int iCount=pdu->uiMsgLen/sizeof(FileInfo);
    QList<FileInfo*>flieList;
    for(int i=0;i<iCount;i++)
    {
        FileInfo* pFileInfo=new FileInfo;
        memcpy(pFileInfo,pdu->caMsg+i*sizeof(FileInfo),sizeof(FileInfo));
        flieList.append(pFileInfo);
        qDebug()<<"ResHandler pFileInfo->caName"<<pFileInfo->caName<<"<ResHandler pFileInfo->caType"<<pFileInfo->caType;
    }
    Index::getInstance().getFile()->updateFile_LW(flieList);
}

void ResHandler::moveFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    if(ret)
    {
        //QMessageBox::information(&Index::getInstance(),"提示","创建文件夹成功");
        Index::getInstance().getFile()->flushFile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","移动失败");
    }

}

void ResHandler::uploadFileInit()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    qDebug()<<"uploadFileInit() ret"<<ret;
    if(ret)
    {
        Index::getInstance().getFile()->uploadFile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","上传文件失败");
    }

}

void ResHandler::uploadFile()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    qDebug()<<"uploadFile() ret"<<ret;
    if(ret)
    {
        Index::getInstance().getFile()->flushFile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","上传文件失败");
    }

}

void ResHandler::shareFileResend()
{
    QString strSharePath=QString(pdu->caMsg);
    int index=strSharePath.lastIndexOf("/");
    if(index == -1) index = strSharePath.lastIndexOf("\\");
    QString strFileName = strSharePath.right(strSharePath.size()-index-1);
    int ret=QMessageBox::question(
                &Index::getInstance(),
                "分享文件",
                QString("%1分享文件%2\n是否接收？").arg(pdu->caData).arg(strFileName));
    if(ret!=QMessageBox::Yes)
    {
        return ;
    }
    PDU*respdu=mkPDU(pdu->uiMsgLen);
    respdu->uiType=ENUM_TYPE_SHARE_FILE_AGREE_REQUEST;
    memcpy(respdu->caData,Client::getInstance().strLoginName.toStdString().c_str(),32);
    memcpy(respdu->caMsg,pdu->caMsg,pdu->uiMsgLen);
    Client::getInstance().sendMsg(respdu);
}

void ResHandler::shareFileAgree()
{
    bool ret;
    memcpy(&ret,pdu->caData,sizeof(bool));
    qDebug()<<"uploadFile() ret"<<ret;
    if(ret)
    {
        Index::getInstance().getFile()->flushFile();
    }
    else
    {
        QMessageBox::information(&Index::getInstance(),"提示","接收文件失败");
    }
}
