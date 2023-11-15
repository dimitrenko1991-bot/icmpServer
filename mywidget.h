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
    uchar lastOctetIP=1;

    QStringListModel* pmodel;
    QString currentIP="d";
    QStringList lst;
    Q_INVOKABLE bool contentis(QString ip);

signals:
     void sendToQml(int lastOct);

private:

    QProcess processPing;
    QProcess processARP;
    void timerEvent(QTimerEvent *event);
    void nextPing();


public slots:
    void slotFinishProcesPing(int exitCode, QProcess::ExitStatus exitStatus);
    void slotFinishProcesARP(int exitCode, QProcess::ExitStatus exitStatus);

};

#endif // MYWIDGET_H
