import QtQuick 2.12
import QtQuick.Window 2.12
import QtQuick.Controls 2.3
import QtGraphicalEffects 1.0
import QtQuick.Shapes 1.11
import QtQuick.Layouts 1.3
import QtQuick.Controls.Material 2.3

Window {
    id: window
    visible: true
    width: 1280
    height: 800
    color: "#008aa2"
    title: qsTr("HomeScreen")

    //---------------------------------------
    property var pushButton2_state: "MegaOhm"
    Item {
        id: conectionItem
        Connections {
            target: ShowDown
            function onUpdate_date_time(date, time) {
                element23.text = time;
                element21.text = date;
            }
        }
    }


    //---------------------------------------

    Image {
        id: image
        x: 15
        y: 15
        width: 1250
        antialiasing: false
        smooth: true
        enabled: false
        opacity: 1
        source: "Original (1).png"
        fillMode: Image.PreserveAspectFit

        Rectangle {
            id: rectangle
            x: 5
            y: 74
            width: 256
            height: 132
            color: "#004689"
            radius: 10
            border.width: 0

            Text {
                id: element
                x: 28
                y: 41
                width: 200
                height: 50
                color: "#ffffff"
                text: qsTr("Feedwater")
                fontSizeMode: Text.Fit
                font.weight: Font.Bold
                font.capitalization: Font.MixedCase
                font.family: "Arial"
                font.bold: true
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 40
            }
        }

        Rectangle {
            id: rectangle4
            x: 267
            y: 74
            width: 240
            height: 66
            color: "#d9d9d9"
            radius: 10
            border.color: "#004689"

            Text {
                id: element4
                x: 8
                y: 8
                width: 100
                height: 50
                color: "#004689"
                text: ShowDown.feedWaterC //qsTr("18.2")
                font.family: "Arial"
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.bold: true
                font.pixelSize: 40
            }

            Rectangle {
                id: rectangle5
                x: 0
                y: 66
                width: 240
                height: 66
                color: "#d9d9d9"
                radius: 10
                border.color: "#004689"

                Text {
                    id: element6
                    x: 8
                    y: 8
                    width: 100
                    height: 50
                    color: "#004689"
                    text: ShowDown.feedWaterT//qsTr("25.8")
                    font.bold: true
                    font.family: "Arial"
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 40
                }
            }

            Image {
                id: image10
                x: 149
                y: 81
                width: 50
                fillMode: Image.PreserveAspectFit
                source: "DegCNoBG.png"
            }
        }

        Rectangle {
            id: rectangle10
            x: 267
            y: 485
            width: 240
            height: 66
            color: "#d9d9d9"
            radius: 10
            border.color: "#004689"

            Rectangle {
                id: rectangle11
                x: 0
                y: 66
                width: 240
                height: 66
                color: "#d9d9d9"
                radius: 10
                border.color: "#004689"

                Text {
                    id: element13
                    x: 8
                    y: 10
                    width: 100
                    height: 50
                    color: "#004689"
                    text: ShowDown.reverseOsmT //  qsTr("25.0")
                    font.bold: true
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    font.family: "Arial"
                    font.pixelSize: 40
                }
            }

            Text {
                id: element12
                x: 8
                y: 10
                color: "#004689"
                text: ShowDown.reverseOsmC //qsTr("18.2")
                font.bold: true
                font.family: "Arial"
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 40
            }

            Image {
                id: image13
                x: 156
                y: 81
                width: 50
                fillMode: Image.PreserveAspectFit
                source: "DegCNoBG.png"
            }
        }

        Rectangle {
            id: rectangle14
            x: 915
            y: 705
            width: 125
            height: 60
            color: "#004689"
            radius: 10
            Text {
                id: element22
                x: 23
                y: 11
                width: 80
                height: 38
                color: "#ffffff"
                text: qsTr("Time")
                font.family: "Arial"
                font.bold: true
                font.weight: Font.Bold
                font.pixelSize: 40
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.capitalization: Font.MixedCase
                fontSizeMode: Text.Fit
            }
            border.width: 0
        }

        Rectangle {
            id: rectangle17
            x: 1005
            y: 74
            width: 240
            height: 66
            color: "#d9d9d9"
            radius: 10
            border.color: "#004689"
            Text {
                id: element25
                x: 8
                y: 8
                width: 100
                height: 50
                color: "#004689"
                text: ShowDown.type_IIC //qsTr("18.2")
                font.family: "Arial"
                font.bold: true
                font.pixelSize: 40
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectangle18
                x: 0
                y: 66
                width: 240
                height: 66
                color: "#d9d9d9"
                radius: 10
                border.color: "#004689"
                Text {
                    id: element26
                    x: 8
                    y: 8
                    width: 100
                    height: 50
                    color: "#004689"
                    text: ShowDown.type_IIT //qsTr("25.8")
                    font.family: "Arial"
                    font.bold: true
                    font.pixelSize: 40
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Image {
                    id: image14
                    x: 151
                    y: 15
                    width: 50
                    fillMode: Image.PreserveAspectFit
                    source: "DegCNoBG.png"
                }
            }
        }

        Rectangle {
            id: rectangle19
            x: 745
            y: 211
            width: 256
            height: 132
            color: "#004689"
            radius: 10
            border.width: 0

            Text {
                id: element10
                x: 28
                y: 41
                width: 200
                height: 50
                color: "#ffffff"
                text: qsTr("TOC")
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.bold: true
                font.family: "Arial"
                font.pixelSize: 40
            }
        }

        Rectangle {
            id: rectangle20
            x: 1005
            y: 211
            width: 240
            height: 132
            color: "#d9d9d9"
            radius: 10
            border.color: "#004689"

            Text {
                id: element16
                x: 8
                y: 41
                width: 100
                height: 50
                color: "#004689"
                text: ShowDown.tocC //qsTr("999")
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.bold: true
                font.family: "Arial"
                font.pixelSize: 40
            }

            Text {
                id: element27
                x: 132
                y: 41
                width: 100
                height: 50
                color: "#004689"
                text: qsTr("ppb")
                font.bold: true
                font.family: "Arial"
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 40
            }
        }

        Rectangle {
            id: rectangle21
            x: 745
            y: 349
            width: 256
            height: 132
            color: "#004689"
            radius: 10
            border.width: 0

            Text {
                id: element24
                x: 28
                y: 41
                width: 200
                height: 50
                color: "#ffffff"
                text: qsTr("Volume")
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.bold: true
                font.family: "Arial"
                font.pixelSize: 40
            }
        }

        Rectangle {
            id: rectangle16
            x: 745
            y: 74
            width: 256
            height: 132
            color: "#004689"
            radius: 10
            border.width: 0

            Text {
                id: element17
                x: 28
                y: 41
                width: 200
                height: 50
                color: "#ffffff"
                text: qsTr("Type I")
                font.family: "Arial"
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.bold: true
                font.pixelSize: 40
            }
        }

        Rectangle {
            id: rectangle22
            x: 1005
            y: 349
            width: 240
            height: 132
            color: "#d9d9d9"
            radius: 10
            border.color: "#004689"

            Text {
                id: element29
                x: 132
                y: 44
                width: 100
                height: 50
                color: "#004689"
                text: qsTr("ml")
                font.family: "Arial"
                font.bold: true
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 40
            }

            TextInput {
                id: textInput1
                x: 19
                y: 44
                width: 120
                height: 50
                color: "#004689"
                text: qsTr("99999")
                font.bold: true
                font.family: "Arial"
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 40
            }
        }

        Image {
            id: image3
            x: 5
            y: 5
            width: 60
            source: "9.png"
            fillMode: Image.PreserveAspectFit
        }

        TextInput {
            id: textInput
            x: 71
            y: 5
            width: 436
            height: 60
            color: "#004689"
            text: qsTr("Rahul Oturkar")
            font.capitalization: Font.MixedCase
            selectionColor: "#d9d9d9"
            font.weight: Font.Bold
            horizontalAlignment: Text.AlignLeft
            font.family: "Arial"
            font.bold: true
            font.pixelSize: 40
        }

        Image {
            id: image5
            x: 86
            y: 623
            width: 76
            source: "5.png"
            fillMode: Image.PreserveAspectFit
        }

        Image {
            id: image6
            x: 1102
            y: 5
            width: 143
            source: "TKA_logo-removebg-preview.png"
            fillMode: Image.PreserveAspectFit
        }

        Image {
            id: image15
            x: 745
            y: 485
            width: 501
            fillMode: Image.PreserveAspectFit
            source: "DispensekeyNoBG1.png"
        }

        Text {
            id: element11
            x: 745
            y: 8
            width: 90
            height: 60
            color: "#d50b0b"
            text: qsTr("OFF")
            font.bold: true
            verticalAlignment: Text.AlignTop
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: 40
        }
    }

    Rectangle {
        id: rectangle1
        x: 20
        y: 226
        width: 256
        height: 132
        color: "#004689"
        radius: 10
        Text {
            id: element1
            x: 28
            y: 16
            width: 200
            height: 100
            color: "#ffffff"
            text: qsTr("Reverse Osmosis")
            wrapMode: Text.WordWrap
            font.family: "Arial"
            font.bold: true
            font.weight: Font.Bold
            font.pixelSize: 40
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.capitalization: Font.MixedCase
            fontSizeMode: Text.Fit
        }
        border.width: 0
    }

    Rectangle {
        id: rectangle2
        x: 20
        y: 363
        width: 256
        height: 132
        color: "#004689"
        radius: 10
        Text {
            id: element2
            x: 28
            y: 41
            width: 200
            height: 50
            color: "#ffffff"
            text: qsTr("Type II")
            font.family: "Arial"
            font.bold: true
            font.weight: Font.Bold
            font.pixelSize: 40
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.capitalization: Font.MixedCase
            fontSizeMode: Text.Fit
        }
        border.width: 0
    }

    Rectangle {
        id: rectangle6
        x: 282
        y: 226
        width: 240
        height: 66
        color: "#d9d9d9"
        radius: 10
        border.color: "#004689"

        Rectangle {
            id: rectangle7
            x: 0
            y: 66
            width: 240
            height: 66
            color: "#d9d9d9"
            radius: 10
            border.color: "#004689"

            Text {
                id: element7
                x: 8
                y: 8
                width: 100
                height: 50
                color: "#004689"
                text: ShowDown.type_IIT //qsTr("25.0")
                font.family: "Arial"
                font.bold: true
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 40
            }
        }

        Text {
            id: element5
            x: 8
            y: 10
            width: 100
            height: 50
            color: "#004689"
            text: ShowDown.tankC //qsTr("18.2")
            font.bold: true
            font.family: "Arial"
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: 40

            Image {
                id: image11
                x: 146
                y: 70
                width: 50
                fillMode: Image.PreserveAspectFit
                source: "DegCNoBG.png"
            }
        }

        PushButton {
            id: pushButton1
            x: 132
            y: 277
            enabled: true
            autoRepeat: true
        }

        PushButton {
            id: pushButton
            x: 867
            y: -133
            autoRepeat: true
        }

        PushButton {
            id: pushButton5
            x: 132
            y: 3
            autoRepeat: true
        }
    }

    Rectangle {
        id: rectangle3
        x: 20
        y: 500
        width: 256
        height: 132
        color: "#004689"
        radius: 10
        Text {
            id: element3
            x: 30
            y: 43
            width: 200
            height: 50
            color: "#ffffff"
            text: qsTr("TANK")
            font.family: "Arial"
            font.bold: true
            font.weight: Font.Bold
            font.pixelSize: 40
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.capitalization: Font.MixedCase
            fontSizeMode: Text.Fit
        }

        Image {
            id: image4
            x: 0
            y: 138
            width: 76
            source: "11.png"
            fillMode: Image.PreserveAspectFit
        }
        border.width: 0
    }


    Rectangle {
        id: rectangle8
        x: 282
        y: 363
        width: 240
        height: 66
        color: "#d9d9d9"
        radius: 10
        border.color: "#004689"

        Rectangle {
            id: rectangle9
            x: 0
            y: 66
            width: 240
            height: 66
            color: "#d9d9d9"
            radius: 10
            border.color: "#004689"

            Text {
                id: element9
                x: 8
                y: 8
                width: 100
                height: 50
                color: "#004689"
                text: ShowDown.tankT//qsTr("25.0")
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                font.family: "Arial"
                font.bold: true
                font.pixelSize: 40
            }
        }

        Text {
            id: element8
            x: 8
            y: 8
            width: 100
            height: 50
            color: "#004689"
            text: ShowDown.type_IC//qsTr("18.2")
            font.family: "Arial"
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pixelSize: 40

            Image {
                id: image12
                x: 146
                y: 72
                width: 50
                fillMode: Image.PreserveAspectFit
                source: "DegCNoBG.png"
            }
        }

        PushButton {
            id: pushButton2
            x: 132
            y: -270
            enabled: true
            autoRepeat: true
            onStateChanged: {

                pushButton2_state = state
                console.log(pushButton2_state)
            }
        }

        PushButton {
            id: pushButton3
            x: 132
            y: 3
            autoRepeat: true
        }
    }

    Rectangle {
        id: rectangle12
        x: 20
        y: 720
        width: 125
        height: 60
        color: "#004689"
        radius: 10
        Text {
            id: element20
            x: 23
            y: 11
            width: 80
            height: 38
            color: "#ffffff"
            text: qsTr("Date")
            font.family: "Arial"
            font.bold: true
            font.weight: Font.Bold
            font.pixelSize: 40
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.capitalization: Font.MixedCase
            fontSizeMode: Text.Fit
        }
        border.width: 0
    }

    Rectangle {
        id: rectangle13
        x: 151
        y: 720
        width: 200
        height: 60
        color: "#004689"
        radius: 10
        Text {
            id: element21
            x: 20
            y: 11
            width: 160
            height: 38
            color: "#ffffff"
            text: qsTr("26.01.2024")
            font.family: "Arial"
            font.bold: true
            font.weight: Font.Bold
            font.pixelSize: 40
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.capitalization: Font.MixedCase
            fontSizeMode: Text.Fit
        }
        border.width: 0
    }

    Rectangle {
        id: rectangle15
        x: 1060
        y: 720
        width: 200
        height: 60
        color: "#004689"
        radius: 10
        Text {
            id: element23
            x: 20
            y: 11
            width: 160
            height: 38
            color: "#ffffff"
            text: qsTr("26.01.2024")
            font.family: "Arial"
            font.bold: true
            font.weight: Font.Bold
            font.pixelSize: 40
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.capitalization: Font.MixedCase
            fontSizeMode: Text.Fit
        }
        border.width: 0
    }

    Item {
        id: element30
        x: -658
        y: 585
        width: 200
        height: 200
    }
    Switch {
        id: element31
        x: 856
        y: 21
        width: 160
        height: 60
        text: qsTr("ON")
        font.bold: true
        font.pixelSize: 40
        font.family: "Arial"
        ColorAnimation {
            easing.type: Easing.Linear
            from: "red"
            to: "green"
            duration: 200
        }
        //----------------------------------------
        onPositionChanged: {
            if(position == 1 )
            {
                ShowDown.start();
            }
            else
            {
                ShowDown.stop();
            }
        }
        //----------------------------------------
    }


}




























































































