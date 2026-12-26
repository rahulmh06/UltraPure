import QtQuick 2.0

Item {
    width: 371
    height: 450

    Rectangle {
        id: rectangle
        x: 36
        y: 143
        color: "#ffffff"
        anchors.fill: parent
    }

    Image {
        id: image
        height: 519
        anchors.leftMargin: 0
        anchors.fill: parent
        fillMode: Image.PreserveAspectFit
        source: "IMGSQML/keypadnew.png"
    }


}



