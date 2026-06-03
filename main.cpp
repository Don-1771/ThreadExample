#include <QCoreApplication>
#include <QThreadPool>
#include "widget.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    Widget* produser = new Widget();
    Widget* consumer = new Widget();

    produser->setIsSender(true);
    qInfo() << "Consumer" << consumer->isSender();
    qInfo() << "Produser" << produser->isSender();

    produser->setObjectName("Produser");
    consumer->setObjectName("Consumer");

    produser->setAutoDelete(true);
    consumer->setAutoDelete(true);

    QThreadPool pool = QThreadPool::globalInstance();

    QObject::connect(produser, &Widget::started, consumer, &Widget::workStarted);
    QObject::connect(produser, &Widget::update, consumer, &Widget::workUpdate);
    QObject::connect(produser, &Widget::finished, consumer, &Widget::workFinished);

    pool.start(produser);
    pool.start(consumer);

    return a.exec();
}
