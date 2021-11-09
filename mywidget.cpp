#include "mywidget.h"
#include "QPushButton"

#include "QVBoxLayout"
#include "QDebug"



myWidget::myWidget(QWidget *parent) : QWidget(parent)
{

    pmodel = new QStringListModel(this);

       pmodel->setStringList(lst);

    process.setProgram("ping");

    connect(&process, SIGNAL(finished(int,QProcess::ExitStatus)), SLOT(slotFinishProces(int,QProcess::ExitStatus)));

//    connect(&process, &QProcess::finished, [=] (int exitCode, QProcess::ExitStatus exitStatus)
//    {

//       // qDebug()<<currentIP<<"exitCode"<<exitCode<<"ExitStatus"<<exitStatus;

//        if ((!exitCode)&&(exitStatus==QProcess::NormalExit)) // пингуется
//        {

//         //   qDebug()<<"!! "<<currentIP;
//            if (!lst.contains(currentIP))
//            {
//                lst.append(currentIP);
//                pmodel->setStringList(lst);
//               // pmodel->setData(pmodel->index(0),"5",Qt::UserRole+1);

//            }

//        }
//        else // не пингуется
//        {
//            if (lst.contains(currentIP))
//            {
//                lst.removeAll(currentIP);
//               // pmodel->setStringList(lst);
//            }
//        }

//        emit sendToQml(currentIP);

//    });


    startTimer(200);

    QVBoxLayout * vlayout = new QVBoxLayout(this);

    QPushButton *push = new QPushButton("1");

    vlayout->addWidget(push);


     connect(push, &QPushButton::clicked, [=] () {

           // label.setText(QString::number(hj++));
         if (lst.count()>30) lst.clear();

         qDebug()<<"dsa";

            for (int i = 0; i < 10; ++i) {
                lst << "Item" + QString::number(i);
            }
             pmodel->setStringList(lst);

     });

}

void myWidget::slotFinishProces(int exitCode, QProcess::ExitStatus exitStatus)
{

   //  qDebug()<<currentIP<<"exitCode"<<exitCode<<"ExitStatus"<<exitStatus;

    if ((!exitCode)&&(exitStatus==QProcess::NormalExit)) // пингуется
    {

        //   qDebug()<<"!! "<<currentIP;
        if (!lst.contains(currentIP))
        {
            lst.append(currentIP);
            pmodel->setStringList(lst);
            // pmodel->setData(pmodel->index(0),"5",Qt::UserRole+1);

        }

    }
    else // не пингуется
    {
        if (lst.contains(currentIP))
        {
            lst.removeAll(currentIP);
            // pmodel->setStringList(lst);
        }
    }

    emit sendToQml(currentIP);


}

void myWidget::timerEvent(QTimerEvent *event)
{
    Q_UNUSED(event)

    if (process.state()==QProcess::Running)
    {
        process.kill();
    }
    else
    {
        currentIP = "192.168.1."+QString::number(lastOctetIP==254?lastOctetIP=1:++lastOctetIP);

        process.setArguments(QStringList()<<currentIP<<"-c"<<"1");

        process.start();
    }

}
