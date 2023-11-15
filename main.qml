import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Controls.Styles 1.4
import QtCharts 2.3
import QtQuick.Window 2.0



//ApplicationWindow {
//        width: 640
//        height: 480
//        visible: true
//        title: qsTr("Scroll")

//Rectangle {
//    width: 200
//    height: 200
//    Text {
//        anchors.centerIn: parent
//        text: myText
//    }

//    MouseArea {
//           anchors.fill: parent
//           onPressed: {
//               myWidget.setWindowTitle("Hello from QML");
//              // myWidget.slotDisplayDialog();
//           }
//       }

//        }

//}



ApplicationWindow {


    width: 640
    height: 1080
    visible: true
    title: myText
  //  visibility: "FullScreen"
    flags: Qt.FramelessWindowHint

    x: Screen.width-650
    y: 30

    property var starttime

    QtObject {
      //  property var locale: Qt.locale()
        property date currentTime: new Date()
       // property string timeString


        Component.onCompleted:
        {
          //  timeString = currentTime.toLocaleTimeString(locale, Locale.ShortFormat);
          //  print(Date.fromLocaleTimeString(locale, timeString, Locale.ShortFormat));

            var hh =parseInt(Qt.formatTime(currentTime, "hh"))*60  // часы
            starttime =parseInt(Qt.formatTime(currentTime, "mm"))+hh+2  // часы

        }
    }

    ScrollView {
        id: scrl
        anchors.fill: parent
        ScrollBar.vertical.policy: ScrollBar.AlwaysOn
        anchors.topMargin: 15

        property int countTimer: 0

        ListView
        {
            id: listView
            width: parent.width
            model: myModel

            anchors.fill: parent
            anchors.topMargin: -10

            delegate: ItemDelegate
            {
                id: mydelegate
                width: listView.width-20
                onClicked: console.log("clicked:", model.display)
                height: 60

//                Text
//                {
//                    anchors.fill: parent;
//                    color: "white";

//                    text: model.display;
//                    font.pointSize: 18

                    ChartView
                    {
                        id: charts
                        title: model.display;
                        anchors.fill: parent
                        legend.visible:  false
                        antialiasing:  true
                        opacity: 1
                       // backgroundColor: "dark"
                        theme:ChartView.ChartThemeBlueCerulean
                        margins.left: 5
                        margins.bottom: 10
                        margins.right: 5
                        margins.top:  5

                   //     animationOptions: ChartView.ChartThemeBlueNcs

                        titleColor: "white"

                        property int first: 0

                        ValueAxis
                        {
                            id: axisX
                            min: 450 //8:00
                            max: 1040 //17:00
                            visible: false
                        }
                        ValueAxis
                        {
                            id: axisY
                            min: -1
                            max: 20
                            visible: false
                        }


                        LineSeries
                        {
                            id: seriesGreen
                            axisX:axisX
                            axisY:axisY
                            color: "greenyellow"
                            width: 5


//                            borderWidth: 1
//                            markerSize: 1
//                            borderColor: "green"


                        }
                        LineSeries
                        {
                            id: seriesRed
                            axisX:axisX
                            axisY:axisY
                            color: "firebrick"
                            width: 5
//                            borderColor: "red"
//                            borderWidth: 1
//                            markerSize: 1
                        }
                        LineSeries
                        {
                            id: seriesAzure
                            axisX:axisX
                            axisY:axisY
                            color: "grey"
                            width: 5

                        }


                        ScatterSeries
                        {
                            id: seriesDark
                            axisX:axisX
                            axisY:axisY
                            color: "purple"
                            borderColor: "purple"
                            borderWidth: 2
                            markerSize: 2
                        }


                            Timer
                            {
                                id: refreshTimer
                                interval: 60*1000

                                running: true
                                repeat: true

                                onTriggered:
                                {
                                    if (charts.first==0)
                                    {
                                        for (var i=400; i<=480; i++)
                                        {
                                             seriesDark.append(i,5)
                                        }

                                        for (var i=720; i<=760; i++)
                                        {
                                             seriesDark.append(i,5)
                                        }

                                        for (var i=1000; i<=1040; i++)
                                        {
                                             seriesDark.append(i,5)
                                        }

                                        seriesDark.append(540,5)
                                        seriesDark.append(600,5)
                                        seriesDark.append(660,5)

                                        seriesDark.append(780,5)
                                        seriesDark.append(840,5)
                                        seriesDark.append(900,5)
                                        seriesDark.append(960,5)



                                        var today = new Date();
                                        today.setUTCHours(today.getUTCHours());

                                        var hh =parseInt(Qt.formatTime(today, "hh"))*60  // часы
                                        var mm =parseInt(Qt.formatTime(today, "mm"))+hh  // часы


                                        //console.log("clicked:")

                                        for (var i=450; i<=starttime; i++)
                                        {
                                             seriesAzure.append(i,1)
                                        }

                                        charts.first=1


                                        for (var i=starttime+1; i<mm; i++)
                                        {
                                             seriesRed.append(i,1)
                                        }
                                    }

                                    var today = new Date();
                                    today.setUTCHours(today.getUTCHours());

                                    var hh =parseInt(Qt.formatTime(today, "hh"))*60  // часы
                                    var mm =parseInt(Qt.formatTime(today, "mm"))+hh  // часы


                                   // console.log("clicked:", mm)


                                  //  scrl.countTimer=scrl.countTimer+1

                                    if (appCore.contentis(model.display))
                                    {
                                        seriesGreen.append(mm,1)
                                        seriesRed.append(mm,-100)
                                    }
                                    else
                                    {
                                        seriesGreen.append(mm,-100)
                                        seriesRed.append(mm,1)
                                    }
                                }
                            }

                    }
              //  }
          // }
            }

        }

    }

    Item
    {
        id: formTitle
        anchors.top: parent.top
       // anchors.right: parent.right
        anchors.rightMargin: 5

        width: 100
        height: 8

        Text
        {
            id: textTitle
            anchors.fill: parent
            text: ""
            color: "white"
        }

//        Rectangle
//        {
//        anchors.fill: parent
//        color: "red"
//        }

    }


    Connections
    {
        target: appCore // Указываем целевое соединение
        /* Объявляем и реализуем функцию, как параметр
         * объекта и с имененем похожим на название сигнала
         * Разница в том, что добавляем в начале on и далее пишем
         * с заглавной буквы
         * */
        onSendToQml:
        {

            title = lastOct?"192.168.1."+lastOct:"" // Устанавливаем счётчик в текстовый лейбл

            textTitle.anchors.leftMargin = lastOct*((scrl.width-100)/255)

            textTitle.text = title

            if (lastOct>128)
                textTitle.opacity = (255 - lastOct)/128
            else
                textTitle.opacity = (lastOct)/128

          //  series.append(2,5);
         //   series.append(20,50);
        }
    }

}
