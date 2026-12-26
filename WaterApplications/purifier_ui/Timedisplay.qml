import QtQuick 2.0

Item {
    id: timeid
    width: 100
    height: 40

    Rectangle {
        id: rectangle
        color: "#004689"
        radius: 8
        anchors.fill: parent

        Text {
            id: element
            height: 43
            color: "#ffffff"
            font.family: "Arial"
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            anchors.fill: parent
            font.pixelSize: 24
            // No need to define updateText() here
        }
    }

    // JavaScript function to update the text with current time
    function updateText() {
        var now = new Date();
        var hours = now.getHours().toString().padStart(2, '0');
        var minutes = now.getMinutes().toString().padStart(2, '0');
        var seconds = now.getSeconds().toString().padStart(2, '0');
        element.text = hours + ":" + minutes + ":" + seconds;
    }

    // Call the function initially to set the initial time
    Component.onCompleted: {
        updateText();
    }

    // Update the text every second
    Timer {
        interval: 1000 // 1 second
        repeat: true
        running: true
        onTriggered: {
            updateText();
        }
    }
}
