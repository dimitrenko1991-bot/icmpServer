#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include "QLabel"
#include "QProcess"
#include <QStringListModel>

class myWidget : public QWidget
{
    Q_OBJECT
public:
    explicit myWidget(QWidget *parent = nullptr);
    uchar lastOctetIP=0;

    QStringListModel* pmodel;
    QString currentIP="d";

signals:
     void sendToQml(QString nameIP);

private:

    QProcess process;
    void timerEvent(QTimerEvent *event);
    QStringList lst;

public slots:
    void slotFinishProces(int exitCode, QProcess::ExitStatus exitStatus);

};

#endif // MYWIDGET_H
