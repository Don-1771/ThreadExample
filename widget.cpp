#include "widget.h"
//---------------------------------------------------------------------------------------
Widget::Widget(QObject *parent) : m_isSender(false) {}
//---------------------------------------------------------------------------------------
bool Widget::isSender() const
{
    return m_isSender;
}
//---------------------------------------------------------------------------------------
void Widget::setIsSender(bool newIsSender)
{
    m_isSender = newIsSender;
}
//---------------------------------------------------------------------------------------
bool Widget::isActive() const
{
    return m_isActive;
}
//---------------------------------------------------------------------------------------
void Widget::setIsActive(bool newIsActive)
{
    m_isActive = newIsActive;
}
//---------------------------------------------------------------------------------------
void Widget::workStarted()
{
    qInfo() << this << "Started work" << sender();
}
//---------------------------------------------------------------------------------------
void Widget::workFinished()
{
    qInfo() << this << "Finished work";
    m_isActive = false;
}
//---------------------------------------------------------------------------------------
void Widget::workUpdate(int i)
{
    qInfo() << this << "Update work" << i << sender();
}
//---------------------------------------------------------------------------------------
void Widget::run()
{
    if(m_isSender)
    {
        qInfo() << this << "Starting work...";
        emit started();
        for(int i=0; i<10; ++i){
            qInfo() << this << "Update...";
            QThread::currentThread()->msleep(500);
            emit update(i);
        }
        qInfo() << this << "Finished...";
        emit finished();
    }
    else
    {
        qInfo() << this << "Active";
        m_isActive = true;
        while(m_isActive){
            QThread::currentThread()->msleep(100);
        }
    }
    qInfo() << this << "Done";
}
//---------------------------------------------------------------------------------------
