#include "mywidget.h"
#include "QPushButton"

#include "QVBoxLayout"
#include "QDebug"
#include "QSettings"



myWidget::myWidget(QWidget *parent) : QWidget(parent)
{

    pmodel = new QStringListModel(this);

       pmodel->setStringList(lst);

    processPing.setProgram("ping");
    processARP.setProgram("arp");

    connect(&processPing, SIGNAL(finished(int,QProcess::ExitStatus)), SLOT(slotFinishProcesPing(int,QProcess::ExitStatus)));
    connect(&processARP, SIGNAL(finished(int,QProcess::ExitStatus)), SLOT(slotFinishProcesARP(int,QProcess::ExitStatus)));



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

            for (int i = 0; i < 10; ++i) {
                lst << "Item" + QString::number(i);
            }
             pmodel->setStringList(lst);

     });

}


bool myWidget::contentis(QString ip)
{
    return lst.contains(ip.left(ip.indexOf("MAC")-1));
}


void myWidget::slotFinishProcesARP(int exitCode, QProcess::ExitStatus exitStatus)
{

    QString str;

    if ((!exitCode)&&(exitStatus==QProcess::NormalExit))
    {
        str = processARP.readAll();

        int pos =  str.indexOf("at ");

        if (pos>=0)
        {
            str=str.mid(pos+3,17);
        }

    }


    // поиск по базе

    QSettings baza("MACvsID.ini",QSettings::IniFormat);

    if (baza.contains(str.toUpper()))
    {
        str+=" "+baza.value(str.toUpper()).toString();
    }
    else
    {
        str+=" NoName";
    }

    if (currentIP=="192.168.1.150") str = trUtf8("SERVER Git"); // заглушка для своего IP

    if (pmodel->insertRow(pmodel->rowCount()))
    {
        QModelIndex index = pmodel->index(pmodel->rowCount()-1,0);
      //  pmodel->setData(index, currentIP+" MAC:"+str.toUtf8()+"", Qt::DisplayRole);
        QString strTemp = currentIP+" MAC:"+str+"";
        pmodel->setData(index, strTemp.toLatin1(), Qt::DisplayRole);
    }

}


void myWidget::slotFinishProcesPing(int exitCode, QProcess::ExitStatus exitStatus)
{

   //  qDebug()<<currentIP<<"exitCode"<<exitCode<<"ExitStatus"<<exitStatus;

    if ((!exitCode)&&(exitStatus==QProcess::NormalExit)) // пингуется
    {

        //   qDebug()<<"!! "<<currentIP;
        if (!lst.contains(currentIP))
        {

            bool findIPinQML=false;

            foreach (const QString &str, pmodel->stringList())
            {
                QString ip = str.left(str.indexOf("MAC")-1);
                if (currentIP==ip)
                {
                    findIPinQML=true;
                }
            };

            lst.append(currentIP);

            if (!findIPinQML)
            {
                processARP.setArguments(QStringList()<<"-a"<<currentIP);
                processARP.start();
            }
        }

    }
    else // не пингуется
    {
        if (lst.contains(currentIP))
        {
             lst.removeAll(currentIP);
//            for (int var = 0; var < pmodel->rowCount()-1; ++var)
//            {
//                QModelIndex index = pmodel->index(var,0);
//                qDebug()<<pmodel->data(index);
//                if (pmodel->data(index)==currentIP)
//                {
//                    pmodel->setData(index, 0 , Qt::UserRole);
//                    //pmodel->buddy()
//                }
//            }
          //  lst.removeAll(currentIP);
            // pmodel->setStringList(lst);
        }
    }

    emit sendToQml(currentIP);


}

void myWidget::timerEvent(QTimerEvent *event)
{
    Q_UNUSED(event)

    if (processPing.state()==QProcess::Running)
    {
        processPing.kill();
    }
    else
    {
        currentIP = "192.168.1."+QString::number(lastOctetIP==254?lastOctetIP=1:++lastOctetIP);

        processPing.setArguments(QStringList()<<currentIP<<"-c"<<"1");

        processPing.start();
    }

}
