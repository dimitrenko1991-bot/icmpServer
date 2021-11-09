import QtQuick 2.12
import QtQuick.Controls 2.12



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
    height: 480
    visible: true
    title: myText
  //  visibility: "FullScreen"

    ScrollView {
        id: scrl
        anchors.fill: parent



        ListView
        {
            id: listView
            width: parent.width
            model: myModel
            delegate: ItemDelegate
            {
                   Text {anchors.centerIn: parent; color: "white"; text: model.display; font.pointSize: 18}
                   //text: model.display
                   width: listView.width
                   onClicked: console.log("clicked:", model.display)
            }

        }

    }


    Connections {
        target: appCore // Указываем целевое соединение
        /* Объявляем и реализуем функцию, как параметр
         * объекта и с имененем похожим на название сигнала
         * Разница в том, что добавляем в начале on и далее пишем
         * с заглавной буквы
         * */
        onSendToQml: {
            title ="ping "+nameIP // Устанавливаем счётчик в текстовый лейбл
        }
    }

}
