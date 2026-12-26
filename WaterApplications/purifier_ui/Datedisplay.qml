import QtQuick 2.0

Item {
    id: dateid
    width: 107
    height: 43

    Rectangle {
        id: rectangledate
        color: "#004689"
        radius: 8
        anchors.fill: parent

        Text {
            id: elementdate
            color: "#ffffff"
            font.family: "Arial"
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            anchors.fill: parent
            font.pixelSize: 24
        }
    }

    // JavaScript function to update the text with current date
    function updatedate() {
        var now = new Date();
        var year = now.getFullYear();
        var month = (now.getMonth() + 1).toString().padStart(2, '0');
        var day = now.getDate().toString().padStart(2, '0');
        elementdate.text = year + "-" + month + "-" + day;
    }

    // Call the function initially to set the initial date
    Component.onCompleted: {
        updatedate();
    }

    // Update the text every second
    Timer {
        interval: 1000 // 1 second
        repeat: true
        running: true
        onTriggered: {
            updatedate();
        }
    }
}
