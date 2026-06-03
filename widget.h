#ifndef WIDGET_H
#define WIDGET_H

#include <QObject>
#include <QRunnable>
#include <QDebug>
#include <QThread>
#include <QRandomGenerator>

class Widget : public QObject, public QRunnable
{
    Q_OBJECT
private:
    bool m_isSender;
    bool m_isActive;
public:
    explicit Widget(QObject *parent = nullptr);

signals:
    void started();
    void finished();
    void update(int i);

public slots:
    void workStarted();
    void workFinished();
    void workUpdate(int i);
    // QRunnable interface
public:
    void run();
    bool isSender() const;
    void setIsSender(bool newIsSender);
    bool isActive() const;
    void setIsActive(bool newIsActive);
};

#endif // WIDGET_H
