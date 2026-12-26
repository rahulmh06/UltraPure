import QtQuick 2.9
import QtQuick.Window 2.2
import QtQuick.Controls 2.12
import QtQuick.Layouts 1.3

Window {
    id: window
    visible: true
    width: 1280
    height: 800
    color: "#008aa2"
    title: qsTr("Hello World")
    property int tankvalue:0

    property string t2status:t2control.t2Status

    // Image {
    //     id: imageItem
    //     width: 1245
    //     height: 775
    //     anchors.verticalCenterOffset: 0
    //     anchors.horizontalCenterOffset: 0
    //     anchors.topMargin: 17
    //     anchors.horizontalCenter: parent.horizontalCenter
    //     anchors.verticalCenter: parent.verticalCenter
    //     anchors.top: parent.top
    //     z: 1
    //     source: "./IMGSQML/main.png"
    //     visible: true


    // }



    // Timer {
    //     id: timer
    //     interval: 100 // 5 seconds
    //     repeat: false
    //     running: true
    //     onTriggered: {
    //         if (imageItem !== null) {
    //             imageItem.visible = false;
    //         }
    //     }
    // }

    StackLayout {
        id: stackLayout
        anchors.rightMargin: 0
        anchors.bottomMargin: 0
        anchors.leftMargin: 0
        anchors.topMargin: 0
        currentIndex: 0
        anchors.fill: parent

        //index 0 -> dashboard screen
        Item {
            Image {
                id: image1
                anchors.bottomMargin: 8
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit
                Image {
                    id: image2
                    x: 1046
                    y: -1
                    width: 209
                    height: 135
                    source: "IMGSQML/LOGO.png"
                    fillMode: Image.PreserveAspectFit

                    MouseArea {
                        id: mouseArea3
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 8
                        anchors.leftMargin: 0
                        anchors.topMargin: -7
                        anchors.fill: parent
                        onClicked: {
                            stackLayout.currentIndex=1
                        }
                    }
                }

                Rectangle {
                    id: rectangle
                    x: 697
                    y: 22
                    width: 324
                    height: 70
                    color: "#ff0000"
                    radius: 35

                    MouseArea {
                        id: mouseArea
                        anchors.fill: parent
                        onClicked: {
                            if (rectangle.color === Qt.rgba(1, 0, 0, 1)) {
                                rectangle.color = Qt.rgba(0.235, 0.619, 0, 1)
                                moveAnimation.running = true

                                mouseArea2.z=1

                            } else if (rectangle.color === Qt.rgba(0.235, 0.619, 0, 1)) {
                                rectangle.color = Qt.rgba(1, 0, 0, 1)
                                moveAnimationtoback.running=true


                            }
                        }

                        TextInput {
                            id: standby
                            x: 112
                            y: 0
                            width: 212
                            height: 60
                            color: "#ffffff"
                            text: t2status //t2control.t2Status//qsTr("StandBy")
                            font.family: "Arial"
                            readOnly: true
                            anchors.verticalCenterOffset: 5
                            anchors.verticalCenter: parent.verticalCenter
                            font.pixelSize: 45
                            z: -3
                        }

                        MouseArea {
                            id: mouseArea2
                            x: 0
                            y: 0
                            width: 324
                            height: 70
                            z: 2
                            onClicked: {
                                if (rectangle.color === Qt.rgba(1, 0, 0, 1)) {
                                    rectangle.color = Qt.rgba(0.235, 0.619, 0, 1)
                                    moveAnimation.running = true

                                    mouseArea2.z=1
                                    app.start_t2_system();


                                } else if (rectangle.color === Qt.rgba(0.235, 0.619, 0, 1)) {
                                    rectangle.color = Qt.rgba(1, 0, 0, 1)
                                    moveAnimationtoback.running=true

                                    app.stop_t2_system();

                                }
                            }
                        }

                        TextInput {
                            id: tankfill
                            x: 23
                            y: 16
                            width: 234
                            height: 54
                            color: "#ffffff"
                            text: t2status //t2control.t2Status //qsTr("Tank Filling")
                            readOnly: true
                            visible: false
                            font.pixelSize: 40
                            font.family: "Arial"

                            MouseArea {
                                id: mouseArea1
                                x: -19
                                y: -5
                                anchors.rightMargin: -67
                                anchors.bottomMargin: 0
                                anchors.fill: parent
                                onClicked: {
                                    if (rectangle.color === Qt.rgba(1, 0, 0, 1)) {
                                        rectangle.color = Qt.rgba(0.235, 0.619, 0, 1)
                                        moveAnimation.running = true

                                        mouseArea2.z=1
                                    } else if (rectangle.color === Qt.rgba(0.235, 0.619, 0, 1)) {
                                        rectangle.color = Qt.rgba(1, 0, 0, 1)
                                        moveAnimationtoback.running=true

                                    }
                                }
                            }
                        }



                    }
                    NumberAnimation {
                        id: moveAnimation
                        target: rectangle1
                        property: "x" // You can also animate "y" property if needed
                        to: 949 // Target x-coordinate
                        duration: 1000 // Animation duration in milliseconds
                        easing.type: Easing.OutCubic // Easing function for smooth transition
                        running: false // Animation starts when this property is true
                        onStopped: {
                            standby.visible = false
                            tankfill.visible = true
                        }
                    }
                    NumberAnimation {
                        id: moveAnimationtoback
                        target: rectangle1
                        property: "x" // You can also animate "y" property if needed
                        to: 701 // Target x-coordinate
                        duration: 800 // Animation duration in milliseconds
                        easing.type: Easing.OutCubic // Easing function for smooth transition
                        running: false // Animation starts when this property is true
                        onStopped: {
                            standby.visible = true
                            tankfill.visible = false
                        }
                    }
                }

                Rectangle {
                    id: rectangle1
                    x: 701
                    y: 25
                    width: 65
                    height: 65
                    color: "#ffffff"
                    radius: 32



                }


                Image {
                    id: image6
                    x: 30
                    y: 16
                    width: 100
                    height: 100
                    source: "IMGSQML/nameicon2.png"
                    fillMode: Image.PreserveAspectFit

                    MouseArea {
                        id: mouseArea5
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 8
                        anchors.leftMargin: 0
                        anchors.topMargin: -8
                        anchors.fill: parent
                        onClicked: {
                            stackLayout.currentIndex=2
                            textkeybord.visible=true
                        }
                    }
                }

                Rectangle {
                    id: rectangleSevRun1
                    x: 150
                    y: 30
                    width: 362
                    height: 60
                    color: "#00789f"
                    radius: 8

                    Text {
                        id: elementSevRun2
                        x: 8
                        y: 8
                        width: 283
                        height: 44
                        color: "#ffffff"
                        text: qsTr("Service Run")
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignLeft
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 40
                    }

                    Rectangle {
                        id: rectangleSevRun8
                        x: 264
                        y: 8
                        width: 68
                        height: 44
                        color: "#00000000"

                        Text {
                            id: elementSevRun5
                            color: "#ffffff"
                            text: qsTr("OFF")
                            anchors.rightMargin: -8
                            anchors.bottomMargin: 0
                            anchors.leftMargin: 8
                            anchors.topMargin: 0
                            font.family: "Arial"
                            font.bold: true
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            anchors.fill: parent
                            font.pixelSize: 40

                            MouseArea {
                                id: mouseAreaSevRun7
                                anchors.rightMargin: -2
                                anchors.bottomMargin: 0
                                anchors.leftMargin: 2
                                anchors.topMargin: 0
                                anchors.fill: parent
                                onClicked: {
                                    if (elementSevRun5.text === "ON") {
                                        elementSevRun5.text = "OFF";
                                        app.stop_t2_service_run();
                                    } else {
                                        elementSevRun5.text = "ON";
                                        app.start_t2_service_run();
                                    }
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    id: rectanglealarm
                    x: 515
                    y: 30
                    width: 170
                    height: 60
                    color: "#00789f"
                    radius: 8

                    Text {
                        id: elementAlarm
                        x: 8
                        y: 8
                        width: 150
                        height: 44
                        color: "#ffffff"
                        text: alarm.alarmInfo//qsTr("Alarm ")
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignLeft
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 35

                        MouseArea {
                            id: mouseAreaAlarm
                            anchors.rightMargin: -2
                            anchors.bottomMargin: 0
                            anchors.leftMargin: 2
                            anchors.topMargin: 0
                            anchors.fill: parent
                            onClicked: {
                                alarm.reset_alarms();
                            }
                        }
                    }
                }

                Text {
                    id: namebox
                    x: 136
                    y: 26
                    width: 545
                    height: 81
                    color: "#004689"
                    font.family: "Arial"
                    font.bold: true
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 30
                }

                Rectangle {
                    id: rectangle5
                    x: 43
                    y: 720
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element3
                        color: "#ffffff"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.bold: true
                        anchors.rightMargin: 3
                        anchors.bottomMargin: 0
                        anchors.leftMargin: -3
                        anchors.topMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        anchors.fill: parent
                        font.pixelSize: 30
                    }
                }

                Rectangle {
                    id: rectangle6
                    x: 1046
                    y: 720
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element4
                        color: "#ffffff"
                        text: qsTr("Time")
                        anchors.topMargin: 0
                        font.family: "Arial"
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle7
                    x: 43
                    y: 129
                    width: 362
                    height: 60
                    color: "#00789f"
                    radius: 8

                    Text {
                        id: element2
                        x: 8
                        y: 8
                        width: 283
                        height: 44
                        color: "#ffffff"
                        text: qsTr("Temp. Comp.")
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignLeft
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 40
                    }

                    Rectangle {
                        id: rectangle8
                        x: 264
                        y: 8
                        width: 68
                        height: 44
                        color: "#00000000"

                        Text {
                            id: element5
                            color: "#ffffff"
                            text: conductivity.tempComp//qsTr("ON")
                            anchors.rightMargin: -8
                            anchors.bottomMargin: 0
                            anchors.leftMargin: 8
                            anchors.topMargin: 0
                            font.family: "Arial"
                            font.bold: true
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            anchors.fill: parent
                            font.pixelSize: 40

                            MouseArea {
                                id: mouseArea7
                                anchors.rightMargin: -2
                                anchors.bottomMargin: 0
                                anchors.leftMargin: 2
                                anchors.topMargin: 0
                                anchors.fill: parent
                                onClicked: {
                                    if (element5.text === "ON") {
                                        //element5.text = "OFF";
                                        conductivity.temperature_comp_off();
                                    } else {
                                        //element5.text = "ON";
                                        conductivity.temperature_comp_on();
                                    }
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    id: rectangle9
                    x: 417
                    y: 129
                    width: 367
                    height: 60
                    color: "#00789f"
                    radius: 8
                    Text {
                        id: element6
                        x: 8
                        y: 8
                        width: 283
                        height: 44
                        color: "#ffffff"
                        text: qsTr("Recirculation")
                        font.bold: true
                        font.family: "Arial"
                        horizontalAlignment: Text.AlignLeft
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 40
                    }

                    Rectangle {
                        id: rectangle10
                        x: 252
                        y: 8
                        width: 68
                        height: 44
                        color: "#00000000"
                        Text {
                            id: element7
                            color: "#ffffff"
                            text: t2control.recirculation//qsTr("ON")
                            anchors.rightMargin: -25
                            anchors.bottomMargin: 0
                            anchors.leftMargin: 25
                            anchors.topMargin: 0
                            font.family: "Arial"
                            font.bold: true
                            MouseArea {
                                id: mouseArea8
                                anchors.topMargin: 0
                                anchors.rightMargin: -2
                                anchors.bottomMargin: 0
                                anchors.leftMargin: 2
                                anchors.fill: parent
                                onClicked: {
                                    if (element7.text === "ON") {
                                        // element7.text = "OFF";
                                        t2control.systemRecirculation_off();
                                    } else {
                                        // element7.text = "ON";
                                        t2control.systemRecirculation_on();
                                    }
                                }
                            }
                            anchors.fill: parent
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font.pixelSize: 40
                        }
                    }
                }

                Rectangle {
                    id: rectangleRins1
                    x: 796
                    y: 129
                    width: 362
                    height: 60
                    color: "#00789f"
                    radius: 8

                    Text {
                        id: elementRins2
                        x: 8
                        y: 8
                        width: 283
                        height: 44
                        color: "#ffffff"
                        text: qsTr("Rinsing")
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignLeft
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 40
                    }

                    Rectangle {
                        id: rectangleRins8
                        x: 264
                        y: 8
                        width: 68
                        height: 44
                        color: "#00000000"

                        Text {
                            id: elementRins5
                            color: "#ffffff"
                            text: qsTr("OFF")
                            anchors.rightMargin: -8
                            anchors.bottomMargin: 0
                            anchors.leftMargin: 8
                            anchors.topMargin: 0
                            font.family: "Arial"
                            font.bold: true
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            anchors.fill: parent
                            font.pixelSize: 40

                            MouseArea {
                                id: mouseAreaRins7
                                anchors.rightMargin: -2
                                anchors.bottomMargin: 0
                                anchors.leftMargin: 2
                                anchors.topMargin: 0
                                anchors.fill: parent
                                onClicked: {
                                    if (elementRins5.text === "ON") {
                                        elementRins5.text = "OFF";
                                        app.stop_t2_rinse_system();
                                    } else {
                                        elementRins5.text = "ON";
                                        app.start_t2_rinse_system();
                                    }
                                }
                            }
                        }
                    }
                }

                Image {
                    id: image7
                    x: 36
                    y: 195
                    width: 192
                    height: 125
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/fw.png"
                }

                Image {
                    id: image8
                    x: 36
                    y: 302
                    width: 192
                    height: 125
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/ro.png"
                }

                Image {
                    id: image9
                    x: 36
                    y: 419
                    width: 192
                    height: 116
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/type2.png"
                }

                Image {
                    id: image10
                    x: 36
                    y: 519
                    width: 192
                    height: 125
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/tank.png"

                    Image {
                        id: image16
                        x: -5
                        y: 115
                        width: 100
                        height: 77
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/SettingsICON.png"

                        MouseArea {
                            id: usersettings
                            anchors.fill: parent
                            onClicked: {
                                stackLayout.currentIndex=18;

                            }

                        }
                    }

                    Image {
                        id: image17
                        x: 84
                        y: 115
                        width: 100
                        height: 77
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/InformationICON.png"

                        MouseArea {
                            id: performancemouse
                            anchors.fill: parent
                            onClicked: {
                                stackLayout.currentIndex=4;

                            }
                        }
                    }
                }

                Image {
                    id: image12
                    x: 223
                    y: 204
                    width: 223
                    height: 107
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/buttonbg.png"

                    Text {
                        id: t181
                        x: 30
                        y: 8
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.feedWaterC//qsTr("18.20")
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }

                    Text {
                        id: element9
                        x: 30
                        y: 52
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.feedWaterT
                        font.family: "Arial"
                        font.bold: true
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element10
                        x: 128
                        y: 52
                        width: 78
                        height: 41
                        color: "#004689"
                        text: qsTr("°C")
                        font.family: "Arial"
                        font.bold: true
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element11
                        x: 128
                        y: 8
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.feedWaterU//qsTr("MΩ")
                        font.family: "Arial"
                        font.bold: true
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter

                        MouseArea {
                            id: mouseArea10
                            anchors.fill: parent
                            onClicked: {
                                if (element11.text === "μS") {
                                    conductivity.setFeedWaterU("MΩ");
                                    //element11.text = "MΩ";
                                    //t181.text = conductivity.feedWaterC //"18.20";
                                } else {
                                    conductivity.setFeedWaterU("μS");
                                    //element11.text = "μS";
                                    //let num = Number(conductivity.feedWaterC)
                                    //t181.text = (1/num).toFixed(3)//"0.055";
                                }


                            }
                        }
                    }
                }

                Text {
                    id: t182
                    x: 254
                    y: 317
                    width: 78
                    height: 41
                    color: "#004689"
                    text: conductivity.reverseOsmC
                    font.family: "Arial"
                    font.bold: true
                    z: 2
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter

                    Text {
                        id: t183
                        x: 0
                        y: 109
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.type_IIC //qsTr("18.20")
                        font.family: "Arial"
                        font.bold: true
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        z: 2
                    }

                    Text {
                        id: element15
                        x: 0
                        y: 156
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.type_IIT
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        z: 3
                    }

                    Text {
                        id: element16
                        x: 92
                        y: 156
                        width: 78
                        height: 41
                        color: "#004689"
                        text: qsTr("°C")
                        font.family: "Arial"
                        font.bold: true
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        z: 4
                    }

                    Text {
                        id: element17
                        x: 92
                        y: 109
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.type_IIU//qsTr("MΩ")
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea13
                            anchors.fill: parent
                            anchors.bottom: parent.bottom
                            onClicked: {
                                if (element17.text === "μS") {
                                    conductivity.setType_IIU("MΩ");
                                    // element17.text = "MΩ";
                                    // t183.text = conductivity.type_IIC;
                                } else {
                                    conductivity.setType_IIU("μS");
                                    //element17.text = "μS";
                                    //let num = Number(conductivity.type_IIC)
                                    //t183.text = (1/num).toFixed(3)//"0.055";
                                }
                            }
                        }
                        z: 5
                    }

                    Text {
                        id: t184
                        x: 0
                        y: 213
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.tankC;
                        font.family: "Arial"
                        font.bold: true
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        z: 2
                    }

                    Text {
                        id: element18
                        x: 0
                        y: 260
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.tankT;
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        z: 3
                    }

                    Text {
                        id: element19
                        x: 92
                        y: 260
                        width: 78
                        height: 41
                        color: "#004689"
                        text: qsTr("°C")
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        z: 4
                    }

                    Text {
                        id: element20
                        x: 92
                        y: 213
                        width: 78
                        height: 41
                        color: "#004689"
                        text: conductivity.tankU //qsTr("MΩ")
                        font.family: "Arial"
                        font.bold: true
                        font.pixelSize: 30
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea14
                            anchors.fill: parent
                            anchors.bottom: parent.bottom
                            onClicked: {
                                if (element20.text === "μS") {
                                    conductivity.setTankU("MΩ");
                                    //element20.text = "MΩ";
                                    //t184.text = conductivity.tankC;
                                } else {
                                    conductivity.setTankU("μS");
                                    //element20.text = "μS";
                                    //let num = Number(conductivity.tankC)
                                    //t184.text = (1/num).toFixed(3);

                                }
                            }
                        }
                        z: 5
                    }
                }

                Text {
                    id: element14
                    x: 345
                    y: 317
                    width: 78
                    height: 41
                    color: "#004689"
                    text: conductivity.reverseOsmU //qsTr("MΩ")
                    font.bold: true
                    font.family: "Arial"
                    z: 5
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    MouseArea {
                        id: mouseArea12
                        anchors.fill: parent
                        anchors.bottom: parent.bottom
                        onClicked: {
                            if (element14.text === "μS") {
                                conductivity.setReverseOsmU("MΩ");
                                // element14.text = "MΩ";
                                // t182.text = conductivity.reverseOsmC;
                            } else {
                                conductivity.setReverseOsmU("μS");
                                // element14.text = "μS";
                                // let num = Number(conductivity.reverseOsmC)
                                // t182.text = (1/num).toFixed(3)//"0.055";
                            }
                        }

                    }
                }

                Text {
                    id: element12
                    x: 254
                    y: 364
                    width: 78
                    height: 41
                    color: "#004689"
                    text: conductivity.reverseOsmT
                    font.family: "Arial"
                    font.bold: true
                    z: 3
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: element13
                    x: 348
                    y: 364
                    width: 78
                    height: 41
                    color: "#004689"
                    text: qsTr("°C")
                    font.bold: true
                    font.family: "Arial"
                    z: 4
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Image {
                    id: image13
                    x: 223
                    y: 311
                    width: 223
                    height: 107
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/buttonbg.png"
                }

                Image {
                    id: image14
                    x: 223
                    y: 419
                    width: 223
                    height: 107
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/buttonbg.png"
                }

                Image {
                    id: image15
                    x: 223
                    y: 526
                    width: 223
                    height: 107
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/buttonbg.png"
                }

                Image {
                    id: image18
                    x: 862
                    y: 213
                    width: 192
                    height: 107
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/pointofuse.png"
                }

                Image {
                    id: image19
                    x: 862
                    y: 314
                    width: 192
                    height: 107
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/pointofuse.png"
                }

                Image {
                    id: image20
                    x: 862
                    y: 419
                    width: 192
                    height: 107
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/volume2.png"
                }

                Image {
                    id: image21
                    x: 1048
                    y: 190
                    width: 191
                    height: 149
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/buttonbg.png"
                }

                Image {
                    id: image22
                    x: 1048
                    y: 290
                    width: 191
                    height: 149
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/999bg.png"
                }

                Image {
                    id: image23
                    x: 1048
                    y: 398
                    width: 191
                    height: 143
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/999bg.png"
                }

                Image {
                    id: image24
                    x: 862
                    y: 526
                    width: 383
                    height: 144
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/despensebut.png"
                    property int i: 0

                    MouseArea {
                        id: despensemouse
                        anchors.fill: parent
                        onClicked: {
                            if(numkeypad.visible==false)
                            {
                                numkeypad.visible=true
                                backkeypad.visible=true
                                image24.i=1
                            }else if(image24.i===1)
                            {
                                image24.source="IMGSQML/Dispensing.png"
                                image24.i=2
                            }else if(image24.i==2)
                            {
                                var now = new Date();
                                var year = now.getFullYear();
                                var month = (now.getMonth() + 1).toString().padStart(2, '0');
                                var day = now.getDate().toString().padStart(2, '0');
                                date.text= year + "-" + month + "-" + day;

                                var now1 = new Date();
                                var hours1 = now1.getHours().toString().padStart(2, '0');
                                var minutes1 = now1.getMinutes().toString().padStart(2, '0');
                                var seconds1 = now1.getSeconds().toString().padStart(2, '0');
                                time.text = hours1 + ":" + minutes1 + ":" + seconds1;



                                usernamebox.text=namebox.text
                                usernamebox1.text=namebox.text
                                programmedvalue.text=volumevalue.text
                                stackLayout.currentIndex=7;
                            }


                        }
                    }
                }

                Text {
                    id: t185
                    x: 1066
                    y: 218
                    width: 78
                    height: 41
                    color: "#004689"
                    text: conductivity.type_IC
                    font.family: "Arial"
                    font.bold: true
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    z: 2
                }

                Text {
                    id: element21
                    x: 1066
                    y: 265
                    width: 78
                    height: 41
                    color: "#004689"
                    text: conductivity.type_IT
                    font.family: "Arial"
                    font.bold: true
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    z: 3
                }

                Text {
                    id: element22
                    x: 1150
                    y: 265
                    width: 78
                    height: 41
                    color: "#004689"
                    text: qsTr("°C")
                    font.family: "Arial"
                    font.bold: true
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    z: 4
                }

                Text {
                    id: element23
                    x: 1150
                    y: 218
                    width: 78
                    height: 41
                    color: "#004689"
                    text: conductivity.type_IU //qsTr("MΩ")
                    font.family: "Arial"
                    font.bold: true
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    MouseArea {
                        id: mouseArea15
                        anchors.rightMargin: -1
                        anchors.bottomMargin: 4
                        anchors.leftMargin: 1
                        anchors.topMargin: -4
                        anchors.fill: parent
                        anchors.bottom: parent.bottom
                        onClicked: {
                            if (element23.text === "μS") {
                                conductivity.setType_IU("MΩ");
                                // element23.text = "MΩ";
                                // t185.text = conductivity.type_IC;
                            } else {
                                conductivity.setType_IU("μS");
                                // element23.text = "μS";
                                // let num = Number(conductivity.type_IC)
                                // t185.text = (1/num).toFixed(3);
                            }
                        }
                    }
                    z: 5
                }

                Timedisplay {
                    id: timedisplay
                    x: 1139
                    y: 720
                    width: 100
                    height: 43
                }

                Text {
                    id: element24
                    x: 1066
                    y: 345
                    width: 78
                    height: 41
                    color: "#004689"
                    text: qsTr("999")
                    font.pixelSize: 40
                    font.family: "Arial"
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    z: 3
                    horizontalAlignment: Text.AlignHCenter
                }

                Text {
                    id: element25
                    x: 1150
                    y: 345
                    width: 78
                    height: 41
                    color: "#004689"
                    text: qsTr("ppb")
                    font.pixelSize: 40
                    font.family: "Arial"
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    z: 3
                    horizontalAlignment: Text.AlignHCenter
                }

                Text {
                    id: volumevalue
                    x: 1060
                    y: 445
                    width: 111
                    height: 41
                    color: "#004689"
                    text: qsTr("99999")
                    font.pixelSize: 40
                    font.family: "Arial"
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    z: 3
                    horizontalAlignment: Text.AlignHCenter
                }

                Text {
                    id: element27
                    x: 1161
                    y: 445
                    width: 72
                    height: 41
                    color: "#004689"
                    text: qsTr("ml")
                    font.pixelSize: 40
                    font.family: "Arial"
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    z: 3
                    horizontalAlignment: Text.AlignHCenter
                }

                Datedisplay {
                    id: datedisplay
                    x: 136
                    y: 720
                    width: 131
                    height: 43
                }

                MouseArea {
                    id: settingsmouse
                    x: 572
                    y: 650
                    width: 100
                    height: 64
                    z: 6
                    onClicked: {
                        stackLayout.currentIndex=3
                    }
                }

                MouseArea {
                    id: errormouse
                    x: 278
                    y: 720
                    width: 756
                    height: 52
                    onClicked: {
                        stackLayout.currentIndex=5
                    }
                }


                Rectangle {
                    width: 404
                    height: 428
                    x: 452
                    y: 205
                    color: "lightgray"
                    radius: 10

                    Rectangle {
                        id:tankrectangle
                        x: 0
                        y: 214
                        width: 403
                        // 1% of the parent rectangle's width
                        height: parent.height* 0.01
                        anchors.bottom: parent.bottom
                        color: "#40d1ff"
                        radius: 8
                        anchors.bottomMargin: 0
                    }

                    Text {
                        id: percentdisplay
                        x: 148
                        y: 169
                        width: 109
                        height: 40
                        color: "#437fdb"
                        text: level.levelPercent //qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        onTextChanged: {
                            // tankrectangle.radius=8

                            tankvalue=parseInt(percentdisplay.text)
                            console.log("The value of tankvalue is:", tankvalue);

                            if(tankvalue<=100)
                            {
                                tankrectangle.color= "#40d1ff";
                                tankrectangle.height = 428 * (tankvalue / 100);
                            }else if(tankvalue>100 && tankvalue<=109){
                                tankrectangle.color="red";
                                tankrectangle.height = 428;
                            }else{
                                tankrectangle.height =428;
                                tankrectangle.color="red";
                            }
                        }
                    }
                }

                Image {
                    id: image11
                    x: 452
                    y: 533
                    width: 404
                    height: 167
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/tankbottom.png"
                }

                Rectangle {
                    id: backkeypad
                    x: 469
                    y: 656
                    width: 371
                    height: 69
                    color: "#d9d9d9"
                    radius: 8
                    visible: false


                    Text {
                        id: element241
                        color: "#004689"
                        text: qsTr("Back")
                        font.bold: true
                        font.family: "Arial"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 40

                        MouseArea {
                            id: mouseArea17
                            anchors.fill: parent
                            onClicked: {
                                numkeypad.visible=false
                                backkeypad.visible=false
                            }
                        }
                    }
                }

                Numkeypad {
                    id: numkeypad
                    x: 471
                    y: 204
                    visible: false

                    MouseArea {
                        id: oneclick1
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick2
                        x: 136
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick3
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick4
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick5
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick6
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick7
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick8
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick9
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick10
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if (volumevalue.text.length < 5) {
                                volumevalue.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick11
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad.visible=true
                            backkeypad.visible=true
                        }
                    }

                    MouseArea {
                        id: backspacekeypad1
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {

                            volumevalue.text = volumevalue.text.substring(0, volumevalue.text.length - 1);


                        }
                    }
                }




            }

            Item {
                id: element
                Image {
                    id: image
                    anchors.bottomMargin: 8
                    anchors.fill: parent
                    source: "IMGSQML/BG.png"
                    fillMode: Image.PreserveAspectFit


                }
            }
        }
        //index 1 -> model configuration screen
        Item {
            Image {
                id: image3
                source: "IMGSQML/BG.png"
                anchors.bottomMargin: 8
                fillMode: Image.PreserveAspectFit
                anchors.fill: parent

                Image {
                    id: image25
                    x: 36
                    y: 26
                    width: 260
                    height: 113
                    source: "IMGSQML/hwsettings.png"
                    fillMode: Image.PreserveAspectFit
                }

                Rectangle {
                    id: rectangle11
                    x: 309
                    y: 29
                    width: 650
                    height: 108
                    color: "#d9d9d9"
                    radius: 8


                    ListModel {
                        id: listModel
                        ListElement { text: "OmniaPure" }
                        ListElement { text: "OmniaTap" }
                        ListElement { text: "OmniaTap TII" }
                        ListElement { text: "OmniaLab DS" }
                        ListElement { text: "OmniaLab UP" }
                        ListElement { text: "OmniaLab RO" }
                        ListElement { text: "OmniaLab ED" }
                        ListElement { text: "OmniaLab ED+" }
                    }



                    Item {
                        anchors.fill: parent

                        Text {
                            id: currentText
                            property int currentIndex: parseInt(sysenable.sysName)
                            color: "#004689"
                            anchors.centerIn: parent
                            text: listModel.get(currentIndex).text
                            font.bold: true
                            font.family: "Arial"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            font.pixelSize: 50

                            MouseArea {
                                anchors.fill: parent
                                onClicked: {
                                    // currentText.currentIndex = (currentText.currentIndex + 1) % listModel.count
                                    // sysenable.setSysName(toString((currentText.currentIndex + 1) % listModel.count));
                                    sysenable.setSysName((currentText.currentIndex + 1) % listModel.count);
                                }
                            }
                        }
                    }

                    // Connections {
                    //     target: rectangle11
                    //     function onCurrentIndexChanged() {
                    //         currentText.text = listModel.get(currentText.currentIndex).text
                    //         sysenable.setSysName(toString(currentText.currentIndex));
                    //     }
                    // }
                }

                Image {
                    id: image26
                    x: 965
                    y: 21
                    width: 277
                    height: 66
                    source: "IMGSQML/serialno2.png"
                    fillMode: Image.PreserveAspectFit

                    Rectangle {
                        id: rectangle12
                        x: 0
                        y: 62
                        width: 277
                        height: 55
                        color: "#d9d9d9"
                        radius: 8

                        Text {
                            id: serialnovalue
                            color: "#004689"
                            text: qsTr("20240404-999999")
                            font.bold: true
                            font.family: "Arial"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            anchors.fill: parent
                            font.pixelSize: 32

                            MouseArea {
                                id: serialnomouse
                                anchors.fill: parent
                                onClicked: {
                                    numkeypad1.visible=true
                                }
                            }
                        }
                    }
                }

                Image {
                    id: image27
                    x: 36
                    y: 145
                    width: 287
                    height: 571
                    source: "IMGSQML/Group 4.png"
                    fillMode: Image.PreserveAspectFit
                }

                Image {
                    id: image28
                    x: 426
                    y: 149
                    width: 313
                    height: 567
                    source: "IMGSQML/Group 11.png"
                    fillMode: Image.PreserveAspectFit
                }

                Rectangle {
                    id: rectangle13
                    x: 329
                    y: 149
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8

                    Text {
                        id: element29
                        color: "#004689"
                        text: sysenable.feedWaterSense//qsTr("Y")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 50

                        MouseArea {
                            id: mouseArea18
                            anchors.fill: parent
                            onClicked: {
                                if (element29.text === "Y") {
                                    // element29.text = "N";
                                    sysenable.setFeedWaterSense("N");
                                } else {
                                    // element29.text = "Y";
                                    sysenable.setFeedWaterSense("Y");
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    id: rectangle14
                    x: 329
                    y: 243
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element30
                        color: "#004689"
                        text: sysenable.feedWaterCond//qsTr("Y")
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea19
                            anchors.fill: parent
                            onClicked: {
                                if (element30.text === "Y") {
                                    // element30.text = "N";
                                    sysenable.setFeedWaterCond("N");
                                } else {
                                    // element30.text = "Y";
                                    sysenable.setFeedWaterCond("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle15
                    x: 329
                    y: 337
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element31
                        color: "#004689"
                        text: sysenable.roWaterCond//qsTr("Y")
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 0
                        anchors.topMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea20
                            anchors.fill: parent
                            onClicked: {
                                if (element31.text === "Y") {
                                    // element31.text = "N";
                                    sysenable.setRoWaterCond("N");
                                } else {
                                    // element31.text = "Y";
                                    sysenable.setRoWaterCond("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle16
                    x: 329
                    y: 436
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element32
                        color: "#004689"
                        text: sysenable.typeIICond//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea21
                            anchors.fill: parent
                            onClicked: {
                                if (element32.text === "Y") {
                                    // element32.text = "N";
                                    sysenable.setTypeIICond("N");
                                } else {
                                    // element32.text = "Y";
                                    sysenable.setTypeIICond("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle17
                    x: 329
                    y: 530
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element33
                        color: "#004689"
                        text: sysenable.tankLevel//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea22
                            anchors.fill: parent
                            onClicked: {
                                if (element33.text === "Y") {
                                    // element33.text = "N";
                                    sysenable.setTankLevel("N");
                                } else {
                                    // element33.text = "Y";
                                    sysenable.setTankLevel("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle18
                    x: 329
                    y: 628
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element34
                        color: "#004689"
                        text: sysenable.typeICond//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea23
                            anchors.fill: parent
                            onClicked: {
                                if (element34.text === "Y") {
                                    // element34.text = "N";
                                    sysenable.setTypeICond("N");
                                } else {
                                    // element34.text = "Y";
                                    sysenable.setTypeICond("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle19
                    x: 730
                    y: 149
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element35
                        color: "#004689"
                        text: sysenable.EDIPresent//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea24
                            anchors.fill: parent
                            onClicked: {
                                if (element35.text === "Y") {
                                    // element35.text = "N";
                                    sysenable.setEDIPresent("N");
                                } else {
                                    // element35.text = "Y";
                                    sysenable.setEDIPresent("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle20
                    x: 730
                    y: 243
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element36
                        color: "#004689"
                        text: sysenable.UVPresent//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea25
                            anchors.fill: parent
                            onClicked: {
                                if (element36.text === "Y") {
                                    // element36.text = "N";
                                    sysenable.setUVPresent("N");
                                } else {
                                    // element36.text = "Y";
                                    sysenable.setUVPresent("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle21
                    x: 730
                    y: 337
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element37
                        color: "#004689"
                        text: sysenable.volumeDisp//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea26
                            anchors.fill: parent
                            onClicked: {
                                if (element37.text === "Y") {
                                    // element37.text = "N";
                                    sysenable.setVolumeDisp("N");
                                } else {
                                    // element37.text = "Y";
                                    sysenable.setVolumeDisp("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle22
                    x: 730
                    y: 431
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element38
                        color: "#004689"
                        text: sysenable.pressureSence//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea27
                            anchors.fill: parent
                            onClicked: {
                                if (element38.text === "Y") {
                                    // element38.text = "N";
                                    sysenable.setPressureSence("N");
                                } else {
                                    // element38.text = "Y";
                                    sysenable.setPressureSence("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle23
                    x: 730
                    y: 530
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element39
                        color: "#004689"
                        text: sysenable.flowMeter//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea28
                            anchors.fill: parent
                            onClicked: {
                                if (element39.text === "Y") {
                                    // element39.text = "N";
                                    sysenable.setFlowMeter("N");
                                } else {
                                    // element39.text = "Y";
                                    sysenable.setFlowMeter("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle24
                    x: 730
                    y: 624
                    width: 103
                    height: 92
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element40
                        color: "#004689"
                        text: sysenable.ext24V//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea29
                            anchors.fill: parent
                            onClicked: {
                                if (element40.text === "Y") {
                                    // element40.text = "N";
                                    sysenable.setExt24V("N");
                                } else {
                                    // element40.text = "Y";
                                    sysenable.setExt24V("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle25
                    x: 1133
                    y: 149
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element41
                        color: "#004689"
                        text: sysenable.totalFlowGen//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea30
                            anchors.fill: parent
                            onClicked: {
                                if (element41.text === "Y") {
                                    // element41.text = "N";
                                    sysenable.setTotalFlowGen("N");
                                } else {
                                    // element41.text = "Y";
                                    sysenable.setTotalFlowGen("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle26
                    x: 1133
                    y: 243
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element42
                        color: "#004689"
                        text: sysenable.totalVolume//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea31
                            anchors.fill: parent
                            onClicked: {
                                if (element42.text === "Y") {
                                    // element42.text = "N";
                                    sysenable.setTotalVolume("N");
                                } else {
                                    // element42.text = "Y";
                                    sysenable.setTotalVolume("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle27
                    x: 1133
                    y: 342
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element43
                        color: "#004689"
                        text: sysenable.alarmShow//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea32
                            anchors.fill: parent
                            onClicked: {
                                if (element43.text === "Y") {
                                    // element43.text = "N";
                                    sysenable.setAlarmShow("N");
                                } else {
                                    // element43.text = "Y";
                                    sysenable.setAlarmShow("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle28
                    x: 1133
                    y: 436
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element44
                        color: "#004689"
                        text: sysenable.TOC//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        MouseArea {
                            id: mouseArea33
                            anchors.fill: parent
                            onClicked: {
                                if (element44.text === "Y") {
                                    // element44.text = "N";
                                    sysenable.setTOC("N");
                                } else {
                                    // element44.text = "Y";
                                    sysenable.setTOC("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle29
                    x: 1133
                    y: 530
                    width: 103
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element45
                        color: "#004689"
                        text: sysenable.tankCond//qsTr("Y")
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: mouseArea34
                            anchors.fill: parent
                            onClicked: {
                                if (element45.text === "Y") {
                                    // element45.text = "N";
                                    sysenable.setTankCond("N");
                                } else {
                                    // element45.text = "Y";
                                    sysenable.setTankCond("Y");
                                }
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle30
                    x: 844
                    y: 624
                    width: 392
                    height: 92
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element46
                        color: "#008aa2"
                        text: qsTr("Back")
                        anchors.leftMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        MouseArea {
                            id: logoback
                            anchors.topMargin: 0
                            anchors.fill: parent
                            anchors.rightMargin: 0
                            anchors.bottomMargin: 0
                            anchors.leftMargin: 0

                            onClicked: {
                                stackLayout.currentIndex=0;
                                sysenable.setSysName(currentText.currentIndex);
                                sysenable.exit();
                            }
                        }
                        font.pixelSize: 50
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle31
                    x: 844
                    y: 149
                    width: 283
                    height: 88
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element47
                        color: "#f5f5f5"
                        wrapMode: Text.WordWrap
                        font.family: "Arial"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 35

                        Image {
                            id: image29
                            y: 30
                            width: 284
                            height: 55
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            source: "IMGSQML/TOTAL Flow Generated.png"
                            fillMode: Image.PreserveAspectFit
                        }
                    }
                }

                Rectangle {
                    id: rectangle32
                    x: 844
                    y: 243
                    width: 283
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image30
                        x: 138
                        y: 41
                        width: 245
                        height: 32
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.horizontalCenter: parent.horizontalCenter
                        source: "IMGSQML/TOTAL Volume.png"
                        fillMode: Image.PreserveAspectFit
                    }
                }

                Rectangle {
                    id: rectangle33
                    x: 844
                    y: 338
                    width: 283
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image31
                        x: 135
                        y: 34
                        width: 230
                        height: 30
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        source: "IMGSQML/Alarm Show.png"
                        fillMode: Image.PreserveAspectFit
                    }
                }

                Rectangle {
                    id: rectangle34
                    x: 844
                    y: 432
                    width: 283
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image32
                        x: 116
                        y: 44
                        width: 284
                        height: 33
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        source: "IMGSQML/TOC.png"
                        fillMode: Image.PreserveAspectFit
                    }
                }

                Rectangle {
                    id: rectangle35
                    x: 844
                    y: 530
                    width: 283
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image33
                        y: 41
                        width: 284
                        height: 26
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        source: "IMGSQML/Tank Cond.png"
                        fillMode: Image.PreserveAspectFit
                    }
                }

                Rectangle {
                    id: rectangle36
                    x: 43
                    y: 720
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element50
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 30
                    }


                }

                Datedisplay {
                    id: datedisplay1
                    x: 136
                    y: 720
                    width: 131
                    height: 43
                }

                Timedisplay {
                    id: timedisplay1
                    x: 1136
                    y: 720
                    width: 100
                    height: 43
                }

                Rectangle {
                    id: rectangle38
                    x: 1046
                    y: 720
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element51
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.bold: true
                        font.family: "Arial"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }
                }

                Numkeypad {
                    id: numkeypad1
                    x: 855
                    y: 156
                    visible: false
                    MouseArea {
                        id: oneclick12
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "1";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick13
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "2";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-2";
                            }
                        }

                    }

                    MouseArea {
                        id: oneclick14
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "3";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick15
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "4";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick16
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "5";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick17
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "6";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick18
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "7";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick19
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "8";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick20
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "9";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick21
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if (serialnovalue.text.length < 15 && serialnovalue.text.length!=8)
                            {
                                serialnovalue.text += "0";
                            }else if(serialnovalue.text.length < 15 && serialnovalue.text.length==8)
                            {
                                serialnovalue.text += "-0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick22
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad1.visible=false

                        }
                    }

                    MouseArea {
                        id: backspacekeypad2
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            serialnovalue.text = serialnovalue.text.substring(0, serialnovalue.text.length - 1);
                        }
                    }
                }
            }
        }
        //index 2 -> login screen
        Item {
            Image {
                id: image4
                anchors.leftMargin: 0
                source: "IMGSQML/BG.png"
                anchors.bottomMargin: 0
                fillMode: Image.PreserveAspectFit
                anchors.fill: parent

                Rectangle {
                    id: rectangle2
                    x: 409
                    y: 186
                    width: 519
                    height: 100
                    color: "#e8d2d2"
                    radius: 50
                    z: 2

                    TextInput {
                        id: name
                        x: 8
                        y: 28
                        width: 503
                        height: 45
                        text: "Enter Name"
                        font.bold: true
                        font.family: "Arial"
                        selectionColor: "#0a0c0b"
                        echoMode: TextInput.Normal
                        font.wordSpacing: -0.2
                        horizontalAlignment: Text.AlignLeft
                        transformOrigin: Item.Center
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea6
                            anchors.rightMargin: -145
                            anchors.topMargin: -29
                            anchors.bottomMargin: -28
                            anchors.fill: parent
                            onClicked: {
                                name.text="";
                                textkeybord.visible=true
                            }
                        }




                    }


                }

                Image {
                    id: image5
                    x: 619
                    y: 60
                    width: 100
                    height: 100
                    z: 1
                    source: "IMGSQML/nameicon.png"
                    fillMode: Image.PreserveAspectFit
                }

                Rectangle {
                    id: rectangle3
                    x: 392
                    y: 171
                    width: 554
                    height: 130
                    color: "#008aa2"
                    radius: 30
                }

                Rectangle {
                    id: rectangle4
                    x: 517
                    y: 438
                    width: 304
                    height: 86
                    color: "#008aa2"
                    radius: 43
                    anchors.verticalCenterOffset: -24
                    anchors.verticalCenter: parent.verticalCenter

                    Text {
                        id: element1
                        x: 77
                        y: 17
                        width: 149
                        height: 59
                        color: "#ffffff"
                        text: qsTr("START")
                        anchors.verticalCenterOffset: 3
                        anchors.rightMargin: 78
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.right: parent.right
                        font.bold: true
                        font.family: "Arial"
                        fontSizeMode: Text.HorizontalFit
                        font.pixelSize: 50

                        MouseArea {
                            id: mouseArea4
                            anchors.leftMargin: -77
                            anchors.topMargin: -14
                            anchors.rightMargin: -76
                            anchors.bottomMargin: -13
                            anchors.fill: parent
                            onClicked: {
                                namebox.text=name.text
                                stackLayout.currentIndex=0
                                textkeybord.visible=false
                            }
                        }
                    }
                }

                Textkeybord {
                    id: textkeybord
                    x: 25
                    y: 506
                    z: 3
                    visible:false

                    Button {
                        id: button
                        x: 7
                        y: 2
                        text: qsTr("1")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button.text;
                            }
                        }

                    }

                    Button {
                        id: button2
                        x: 877
                        y: 60
                        text: qsTr("I")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button2.text;
                            }
                        }
                    }

                    Button {
                        id: button3
                        x: 755
                        y: 60
                        text: qsTr("U")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button3.text;
                            }
                        }
                    }

                    Button {
                        id: button4
                        x: 639
                        y: 60
                        text: qsTr("Y")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button4.text;
                            }
                        }
                    }

                    Button {
                        id: button5
                        x: 511
                        y: 60
                        text: qsTr("T")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button5.text;
                            }
                        }
                    }

                    Button {
                        id: button6
                        x: 384
                        y: 60
                        text: qsTr("R")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button6.text;
                            }
                        }
                    }

                    Button {
                        id: button7
                        x: 251
                        y: 60
                        text: qsTr("E")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button7.text;
                            }}
                    }

                    Button {
                        id: button8
                        x: 137
                        y: 60
                        text: qsTr("W")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button8.text;
                            }}
                    }

                    Button {
                        id: button9
                        x: 20
                        y: 60
                        text: qsTr("Q")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button9.text;
                            }}
                    }

                    Button {
                        id: button10
                        x: 992
                        y: -1
                        text: qsTr("9")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button10.text;
                            }}
                    }

                    Button {
                        id: button11
                        x: 877
                        y: 0
                        text: qsTr("8")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button11.text;
                            }}
                    }

                    Button {
                        id: button12
                        x: 1128
                        y: 0
                        text: qsTr("0")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button12.text;
                            }}
                    }

                    Button {
                        id: button13
                        x: 755
                        y: -1
                        text: qsTr("7")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button13.text;
                            }}
                    }

                    Button {
                        id: button14
                        x: 634
                        y: 5
                        text: qsTr("6")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button14.text;
                            }}
                    }

                    Button {
                        id: button15
                        x: 511
                        y: 5
                        text: qsTr("5")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button15.text;
                            }}
                    }

                    Button {
                        id: button16
                        x: 384
                        y: 3
                        text: qsTr("4")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button16.text;
                            }}
                    }

                    Button {
                        id: button17
                        x: 257
                        y: 0
                        text: qsTr("3")
                        z: 1
                        opacity: 0
                        onClicked: {if(name.text.length<28)
                            {
                                name.text += button17.text;
                            }}
                    }

                    Button {
                        id: button18
                        x: 137
                        y: 3
                        text: qsTr("2")
                        z: 1
                        opacity: 0
                        onClicked: {if(name.text.length<28)
                            {
                                name.text += button18.text;
                            }}
                    }

                    Button {
                        id: button19
                        x: 1005
                        y: 60
                        text: qsTr("O")
                        z: 1
                        opacity: 0
                        onClicked: {if(name.text.length<28)
                            {
                                name.text += button19.text;
                            }}
                    }

                    Button {
                        id: button20
                        x: 1128
                        y: 51
                        text: qsTr("P")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button20.text;
                            }}
                    }

                    Button {
                        id: button21
                        x: 864
                        y: 163
                        text: qsTr("M")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button21.text;
                            }}
                    }

                    Button {
                        id: button22
                        x: 742
                        y: 163
                        text: qsTr("N")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button22.text;
                            }}
                    }

                    Button {
                        id: button23
                        x: 626
                        y: 163
                        text: qsTr("B")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button23.text;
                            }}
                    }

                    Button {
                        id: button24
                        x: 498
                        y: 163
                        text: qsTr("V")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button24.text;
                            }
                        }
                    }

                    Button {
                        id: button25
                        x: 371
                        y: 163
                        text: qsTr("C")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button25.text;
                            }}
                    }

                    Button {
                        id: button26
                        x: 257
                        y: 163
                        text: qsTr("X")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button26.text;
                            }}
                    }

                    Button {
                        id: button27
                        x: 124
                        y: 163
                        text: qsTr("Z")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button27.text;
                            }}
                    }

                    Button {
                        id: button28
                        x: 7
                        y: 163
                        text: qsTr("_")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button28.text;
                            }}
                    }

                    Button {
                        id: entername
                        x: 992
                        y: 163
                        z: 1
                        opacity: 0
                        onClicked: {
                            namebox.text=name.text
                            stackLayout.currentIndex=0
                            textkeybord.visible=false
                        }
                    }

                    Button {
                        id: backspace
                        x: 1128
                        y: 163
                        z: 1
                        opacity: 0
                        onClicked: {
                            name.text = name.text.substring(0, name.text.length - 1)
                        }

                    }

                    Button {
                        id: button31
                        x: 947
                        y: 106
                        text: qsTr("K")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button31.text;
                            }}
                    }

                    Button {
                        id: button32
                        x: 825
                        y: 106
                        text: qsTr("J")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button32.text;
                            }}
                    }

                    Button {
                        id: button33
                        x: 709
                        y: 106
                        text: qsTr("H")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button33.text;
                            }}
                    }

                    Button {
                        id: button34
                        x: 581
                        y: 106
                        text: qsTr("G")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button34.text;
                            }}
                    }

                    Button {
                        id: button35
                        x: 454
                        y: 106
                        text: qsTr("F")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button35.text;
                            }}
                    }

                    Button {
                        id: button36
                        x: 340
                        y: 106
                        text: qsTr("D")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button36.text;
                            }}
                    }

                    Button {
                        id: button37
                        x: 207
                        y: 106
                        text: qsTr("S")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button37.text;
                            }}
                    }

                    Button {
                        id: button38
                        x: 90
                        y: 106
                        text: qsTr("A")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button38.text;
                            }}
                    }

                    Button {
                        id: button39
                        x: 1075
                        y: 106
                        text: qsTr("L")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += button39.text;
                            }}
                    }

                    Button {
                        id: dot
                        x: 147
                        y: 221
                        text: qsTr(".")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += dot.text;
                            }}
                    }

                    Button {
                        id: space
                        x: 257
                        y: 221
                        width: 848
                        height: 40
                        text: qsTr(" ")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(name.text.length<28)
                            {
                                name.text += space.text;
                            }}
                    }

                }


            }
        }
        //index 3 -> settings screen
        Item {
            Image {
                id: image43
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Datedisplay {
                    id: datedisplay3
                    x: 142
                    y: 720
                    width: 137
                    height: 43
                    z: 1
                }

                Timedisplay {
                    id: timedisplay3
                    x: 1140
                    y: 722
                    z: 2
                }

                Image {
                    id: image55
                    x: 487
                    y: 27
                    width: 1235
                    height: 681
                    anchors.horizontalCenterOffset: 1
                    anchors.horizontalCenter: parent.horizontalCenter
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/set.png"

                    MouseArea {
                        id: levelmouse
                        x: 625
                        y: 148
                        width: 592
                        height: 58
                        onClicked: {
                            stackLayout.currentIndex=17;
                        }
                    }

                    MouseArea {
                        id: volumnmouse
                        x: 625
                        y: 212
                        width: 592
                        height: 52
                        onClicked: {
                            stackLayout.currentIndex=16;
                        }
                    }

                    MouseArea {
                        id: conductmouse
                        x: 625
                        y: 270
                        width: 592
                        height: 56
                        onClicked: {
                            stackLayout.currentIndex=14;
                        }
                    }

                    MouseArea {
                        id: dailymouse
                        x: 625
                        y: 395
                        width: 592
                        height: 56
                        onClicked: {
                            stackLayout.currentIndex=12;
                        }
                    }

                    MouseArea {
                        id: errorhistorymouse
                        x: 625
                        y: 457
                        width: 592
                        height: 55
                        onClicked: {
                            stackLayout.currentIndex=13;
                        }

                        MouseArea {
                            id: dataexportmouse
                            x: 0
                            y: 56
                            width: 592
                            height: 58
                        }
                    }

                    MouseArea {
                        id: backsettingsmouse
                        x: 17
                        y: 581
                        width: 591
                        height: 100
                        onClicked: {
                            stackLayout.currentIndex=0
                        }
                    }

                    MouseArea {
                        id: timemouse
                        x: 17
                        y: 515
                        width: 591
                        height: 53
                        onClicked: {
                            stackLayout.currentIndex=11;
                        }
                    }

                    MouseArea {
                        id: replacementmouse
                        x: 17
                        y: 448
                        width: 591
                        height: 61
                        onClicked: {
                            stackLayout.currentIndex=10;
                        }
                    }

                    MouseArea {
                        id: hwsettmouse
                        x: 17
                        y: 148
                        width: 591
                        height: 58
                    }

                    MouseArea {
                        id: hwadjustmouse
                        x: 17
                        y: 212
                        width: 591
                        height: 52
                    }

                    MouseArea {
                        id: datetimemouse
                        x: 17
                        y: 270
                        width: 591
                        height: 56
                        onClicked: {
                            stackLayout.currentIndex=9;
                        }
                    }

                    MouseArea {
                        id: hardwaretestmouse
                        x: 17
                        y: 332
                        width: 591
                        height: 56
                        onClicked: {
                            stackLayout.currentIndex=15;
                        }
                    }

                    MouseArea {
                        id: hwmouse
                        x: 17
                        y: 207
                        width: 591
                        height: 57
                        onClicked: {
                            stackLayout.currentIndex=8;
                        }
                    }
                }

                Rectangle {
                    id: rectangle37
                    x: 40
                    y: 720
                    width: 96
                    height: 43
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element48
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 30
                    }
                }

                Rectangle {
                    id: rectangle47
                    x: 1039
                    y: 722
                    width: 95
                    height: 40
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element49
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 0
                        anchors.topMargin: 0
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 30
                    }
                }
            }
        }
        //index 4 -> hardware performance monitor screen
        Item {
            Image {
                id: image94
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Rectangle {
                    id: rectangle81
                    x: 28
                    y: 24
                    width: 1223
                    height: 84
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element172
                        color: "#d5d5d5"
                        text: qsTr("Hardware Performance Monitor")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 50
                    }
                }

                Rectangle {
                    id: rectangle82
                    x: 28
                    y: 114
                    width: 228
                    height: 125
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element173
                        color: "#d5d5d5"
                        text: qsTr("RO Water")
                        anchors.fill: parent
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }
                }

                Rectangle {
                    id: rectangle83
                    x: 28
                    y: 245
                    width: 228
                    height: 125
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element174
                        color: "#d5d5d5"
                        text: qsTr("EDI")
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle84
                    x: 28
                    y: 376
                    width: 228
                    height: 125
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element175
                        color: "#d5d5d5"
                        text: qsTr("Type II")
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle85
                    x: 262
                    y: 114
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element176
                        color: "#d5d5d5"
                        text: ""
                        anchors.rightMargin: 61
                        anchors.fill: parent
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }
                }

                Rectangle {
                    id: rectangle86
                    x: 262
                    y: 376
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element177
                        color: "#d5d5d5"
                        anchors.rightMargin: 79
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle87
                    x: 263
                    y: 245
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element178
                        color: "#d5d5d5"
                        anchors.rightMargin: 72
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle88
                    x: 494
                    y: 376
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element179
                        color: "#d5d5d5"
                        anchors.rightMargin: 80
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle89
                    x: 495
                    y: 245
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element180
                        color: "#d5d5d5"
                        anchors.rightMargin: 68
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle90
                    x: 495
                    y: 114
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element181
                        color: "#d5d5d5"
                        anchors.rightMargin: 54
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle91
                    x: 727
                    y: 114
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element182
                        color: "#d5d5d5"
                        anchors.rightMargin: 66
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle92
                    x: 727
                    y: 245
                    width: 225
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element183
                        color: "#d5d5d5"
                        anchors.rightMargin: 52
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Rectangle {
                    id: rectangle93
                    x: 726
                    y: 376
                    width: 226
                    height: 125
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element184
                        color: "#d5d5d5"
                        anchors.rightMargin: 56
                        font.bold: true
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Image {
                    id: image95
                    x: 28
                    y: 586
                    width: 581
                    height: 100
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/backbutton.png"

                    MouseArea {
                        id: hpmbackmouse
                        anchors.fill: parent
                        onClicked: {
                            stackLayout.currentIndex=0;
                        }
                    }
                }

                Datedisplay {
                    id: datedisplay18
                    x: 121
                    y: 720
                    width: 142
                    height: 43
                }

                Timedisplay {
                    id: timedisplay18
                    x: 1151
                    y: 720
                    height: 43
                }

                Text {
                    id: element8
                    x: 742
                    y: 376
                    width: 197
                    height: 125
                    color: "#d5d5d5"
                    text: qsTr("Ltr")
                    font.bold: true
                    font.family: "Arial"
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 30
                }

                Text {
                    id: element185
                    x: 278
                    y: 245
                    width: 197
                    height: 125
                    color: "#d5d5d5"
                    text: qsTr("Amp")
                    font.family: "Arial"
                    font.pixelSize: 30
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                }

                Text {
                    id: element186
                    x: 510
                    y: 245
                    width: 197
                    height: 125
                    color: "#d5d5d5"
                    text: qsTr("Volts")
                    font.family: "Arial"
                    font.pixelSize: 30
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                }

                Text {
                    id: element187
                    x: 510
                    y: 114
                    width: 197
                    height: 125
                    color: "#d5d5d5"
                    text: qsTr("bar")
                    font.family: "Arial"
                    font.pixelSize: 30
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                }

                Text {
                    id: element188
                    x: 278
                    y: 115
                    width: 197
                    height: 125
                    color: "#d5d5d5"
                    text: qsTr("Ltr")
                    font.family: "Arial"
                    font.pixelSize: 30
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                }

                Text {
                    id: element189
                    x: 742
                    y: 245
                    width: 197
                    height: 125
                    color: "#d5d5d5"
                    text: qsTr("Ltr")
                    font.family: "Arial"
                    font.pixelSize: 30
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                }

                Text {
                    id: element190
                    x: 742
                    y: 114
                    width: 197
                    height: 125
                    color: "#d5d5d5"
                    text: qsTr("Ltr")
                    font.family: "Arial"
                    font.pixelSize: 30
                    verticalAlignment: Text.AlignVCenter
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                }

                Rectangle {
                    id: rectangle94
                    x: 1058
                    y: 720
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element191
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle95
                    x: 28
                    y: 720
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element192
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }
            }
        }
        //index 5 -> error view screen
        Image {
            id: image34
            width: 100
            height: 100
            source: "IMGSQML/BG.png"
            fillMode: Image.PreserveAspectFit

            Timedisplay {
                id: timedisplay2
                x: 1148
                y: 729
            }

            Datedisplay {
                id: datedisplay2
                x: 148
                y: 727
                width: 135
                height: 43
            }

            Image {
                id: image36
                x: 45
                y: 591
                width: 581
                height: 114
                z: 4
                source: "IMGSQML/backbutton.png"
                fillMode: Image.PreserveAspectFit

                MouseArea {
                    id: errorback
                    anchors.fill: parent
                    onClicked: {
                        stackLayout.currentIndex=0;
                    }
                }
            }

            Rectangle {
                id: rectangle39
                x: 45
                y: 727
                width: 97
                height: 43
                color: "#004689"
                radius: 8

                Text {
                    id: element52
                    color: "#f5f5f5"
                    text: qsTr("Date")
                    font.family: "Arial"
                    font.bold: false
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    anchors.fill: parent
                    font.pixelSize: 30
                }
            }

            Rectangle {
                id: rectangle40
                x: 1048
                y: 729
                width: 94
                height: 40
                color: "#004689"
                radius: 8

                Text {
                    id: element53
                    color: "#f5f5f5"
                    text: qsTr("Time")
                    font.family: "Arial"
                    font.bold: true
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 30
                }
            }

            Rectangle {
                id: rectangle64
                x: 40
                y: 17
                width: 1201
                height: 82
                color: "#ffffff"

                Image {
                    id: image52
                    anchors.rightMargin: 0
                    anchors.bottomMargin: -5
                    anchors.leftMargin: 0
                    anchors.topMargin: 5
                    anchors.fill: parent
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/errorview.png"
                }
            }
        }
        //index 6 -> user settings screen
        Item {
            Image {
                id: image37
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Image {
                    id: image38
                    x: 583
                    y: 391
                    width: 1208
                    height: 705
                    anchors.horizontalCenterOffset: 0
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenterOffset: -33
                    anchors.rightMargin: 36
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.right: parent.right
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/User Settings Home.png"

                    MouseArea {
                        id: type1mouse
                        x: 8
                        y: 175
                        width: 592
                        height: 76
                    }

                    MouseArea {
                        id: type2mouse
                        x: 0
                        y: 251
                        width: 600
                        height: 71
                    }

                    MouseArea {
                        id: levlmouse
                        x: 8
                        y: 328
                        width: 592
                        height: 73
                    }

                    MouseArea {
                        id: recurlation
                        x: 8
                        y: 407
                        width: 592
                        height: 73
                    }

                    MouseArea {
                        id: viewmouse
                        x: 614
                        y: 175
                        width: 586
                        height: 76
                    }

                    MouseArea {
                        id: userback
                        x: 8
                        y: 581
                        width: 592
                        height: 100
                        onClicked: {
                            stackLayout.currentIndex=0
                        }
                    }
                }

                Datedisplay {
                    id: datedisplay4
                    x: 129
                    y: 725
                    width: 139
                    height: 43
                }

                Timedisplay {
                    id: timedisplay4
                    x: 1144
                    y: 728
                }

                Rectangle {
                    id: rectangle96
                    x: 1051
                    y: 725
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element193
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 0
                        anchors.topMargin: 0
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle97
                    x: 36
                    y: 725
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element194
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }
            }
        }
        //index 7 -> dispence report screen
        Item {
            Image {
                id: image39
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Rectangle {
                    id: rectangle41
                    x: 43
                    y: 23
                    width: 1195
                    height: 83
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element54
                        color: "#f5f5f5"
                        text: qsTr("Dispense Report")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 50
                    }
                }

                Rectangle {
                    id: rectangle42
                    x: 43
                    y: 292
                    width: 237
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image42
                        x: 100
                        y: 26
                        width: 126
                        height: 35
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/Time.png"
                    }
                }

                Rectangle {
                    id: rectangle43
                    x: 43
                    y: 576
                    width: 237
                    height: 137
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image46
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 17
                        anchors.topMargin: 0
                        anchors.rightMargin: 17
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/Dispense Comments.png"
                    }
                }

                Rectangle {
                    id: rectangle45
                    x: 43
                    y: 203
                    width: 237
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image41
                        x: 124
                        y: 29
                        width: 113
                        height: 34
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/Date.png"
                    }
                }

                Rectangle {
                    id: rectangle46
                    x: 43
                    y: 473
                    width: 237
                    height: 100
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image45
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 21
                        anchors.topMargin: 0
                        anchors.rightMargin: 21
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/Dispensed Volume ml.png"
                    }
                }

                Rectangle {
                    id: rectangle48
                    x: 43
                    y: 383
                    width: 237
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image44
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 21
                        anchors.topMargin: 0
                        anchors.rightMargin: 21
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/Programmed Volume ml.png"
                    }
                }

                Rectangle {
                    id: rectangle49
                    x: 43
                    y: 112
                    width: 237
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image40
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 19
                        anchors.topMargin: 0
                        anchors.rightMargin: 8
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/User Namelabel.png"
                    }
                }

                Datedisplay {
                    id: datedisplay5
                    x: 137
                    y: 722
                    width: 131
                    height: 43
                }

                Rectangle {
                    id: rectangle44
                    x: 286
                    y: 114
                    width: 952
                    height: 86
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: usernamebox
                        color: "#004689"
                        text: qsTr("")
                        anchors.fill: parent
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignLeft
                        font.pixelSize: 50
                    }
                }

                Rectangle {
                    id: rectangle50
                    x: 662
                    y: 292
                    width: 340
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image48
                        x: 193
                        y: 47
                        width: 197
                        height: 37
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/TOC ppb.png"
                    }
                }

                Rectangle {
                    id: rectangle51
                    x: 662
                    y: 203
                    width: 340
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image47
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 18
                        anchors.topMargin: 0
                        anchors.rightMargin: 18
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/Cm.png"
                    }
                }

                Rectangle {
                    id: rectangle52
                    x: 662
                    y: 473
                    width: 340
                    height: 100
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image50
                        x: 189
                        y: 42
                        width: 142
                        height: 31
                        anchors.bottomMargin: 34
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom
                        anchors.verticalCenter: parent.verticalCenter
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/TC @.png"
                    }
                }

                Rectangle {
                    id: rectangle53
                    x: 662
                    y: 383
                    width: 340
                    height: 88
                    color: "#004689"
                    radius: 8

                    Image {
                        id: image49
                        x: 139
                        y: 46
                        width: 280
                        height: 100
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/Temperaturec.png"
                    }
                }

                Timedisplay {
                    id: timedisplay5
                    x: 1138
                    y: 725
                }

                Rectangle {
                    id: rectangle54
                    x: 286
                    y: 383
                    width: 367
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: programmedvalue
                        color: "#004689"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        z: 2
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle55
                    x: 286
                    y: 292
                    width: 367
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: time
                        color: "#004689"
                        anchors.rightMargin: 0
                        anchors.bottomMargin: -1
                        anchors.leftMargin: 0
                        anchors.topMargin: 1
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        z: 2
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle56
                    x: 289
                    y: 206
                    width: 367
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: date
                        color: "#004689"
                        text: qsTr("")
                        anchors.fill: parent
                        z: 2
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle57
                    x: 286
                    y: 473
                    width: 367
                    height: 100
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: element58
                        color: "#004689"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        z: 2
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle58
                    x: 1008
                    y: 383
                    width: 230
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: element60
                        color: "#004689"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        z: 2
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle59
                    x: 1008
                    y: 292
                    width: 230
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: element61
                        color: "#004689"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        z: 2
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle60
                    x: 1008
                    y: 203
                    width: 230
                    height: 88
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: element62
                        color: "#004689"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        z: 2
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle61
                    x: 1008
                    y: 473
                    width: 230
                    height: 100
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: element63
                        color: "#004689"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        z: 2
                        font.pixelSize: 50
                        font.bold: true
                        font.family: "Arial"
                    }
                }

                Rectangle {
                    id: rectangle62
                    x: 286
                    y: 579
                    width: 716
                    height: 134
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Text {
                        id: element64
                        color: "#004689"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignTop
                        horizontalAlignment: Text.AlignLeft
                        z: 2
                        font.pixelSize: 30
                        font.bold: true
                        font.family: "Arial"

                        MouseArea {
                            id: dispensekeypad
                            anchors.fill: parent
                            onClicked: {
                                stackLayout.currentIndex=39
                            }
                        }
                    }
                }

                Rectangle {
                    id: rectangle63
                    x: 1008
                    y: 576
                    width: 230
                    height: 137
                    color: "#d9d9d9"
                    radius: 8
                    border.color: "#ffffff"

                    Image {
                        id: image51
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/printimg1.png"

                        MouseArea {
                            id: despenseprint
                            anchors.fill: parent
                            onClicked: {
                                numkeypad.visible=false
                                backkeypad.visible=false
                                stackLayout.currentIndex=0;
                                image24.source="IMGSQML/despensebut.png"
                                image24.i=0
                            }
                        }
                    }
                }

                Textkeybord {
                    id: textkeybord1
                    x: 26
                    y: 510
                    visible: false
                }

                Rectangle {
                    id: rectangle98
                    x: 1045
                    y: 725
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element195
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle99
                    x: 44
                    y: 722
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element196
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

            }
        }
        //index 8 -> hardware adjustment screen
        Item {
            Image {
                id: image35
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Datedisplay {
                    id: datedisplay6
                    x: 139
                    y: 716
                    width: 144
                    height: 43
                }

                Timedisplay {
                    id: timedisplay6
                    x: 1129
                    y: 718
                }

                Rectangle {
                    id: rectangle65
                    x: 46
                    y: 626
                    width: 474
                    height: 84
                    color: "#ffffff"

                    Image {
                        id: image53
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/backbutton.png"

                        MouseArea {
                            id: hardwareadjustback
                            anchors.fill: parent
                            onClicked: {
                                stackLayout.currentIndex=3;
                            }
                        }
                    }
                }

                Rectangle {
                    id: rectangle66
                    x: 46
                    y: 222
                    width: 584
                    height: 392
                    color: "#ffffff"

                    Image {
                        id: image54
                        anchors.fill: parent
                        fillMode: Image.PreserveAspectFit
                        source: "IMGSQML/hwadjustnum.png"

                        Text {
                            id: rovalue
                            x: 373
                            y: 0
                            width: 195
                            height: 92
                            color: "#004689"
                            font.bold: true
                            font.family: "Arial"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            font.pixelSize: 30

                            MouseArea {
                                id: ropumpmouse
                                anchors.fill: parent
                                onClicked: {
                                    numkeypad2.visible=true
                                    numkeypad2.inputField=rovalue
                                }
                            }
                        }

                        Text {
                            id: recvalue
                            x: 373
                            y: 98
                            width: 195
                            height: 92
                            color: "#004689"
                            font.pixelSize: 30
                            font.family: "Arial"
                            font.bold: true
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter

                            MouseArea {
                                id: recpumpmouse
                                anchors.fill: parent
                                onClicked: {
                                    numkeypad2.visible=true
                                    numkeypad2.inputField=recvalue
                                }
                            }
                        }

                        Text {
                            id: edivalue
                            x: 373
                            y: 292
                            width: 195
                            height: 92
                            color: "#004689"
                            font.pixelSize: 30
                            font.family: "Arial"
                            font.bold: true
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter

                            MouseArea {
                                id: edipumpmouse
                                anchors.fill: parent
                                onClicked: {
                                    numkeypad2.visible=true
                                    numkeypad2.inputField=edivalue
                                }
                            }
                        }

                        Text {
                            id: disvalue
                            x: 373
                            y: 196
                            width: 195
                            height: 92
                            color: "#004689"
                            font.pixelSize: 30
                            font.family: "Arial"
                            font.bold: true
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter

                            MouseArea {
                                id: dispumpmouse
                                anchors.fill: parent
                                onClicked: {
                                    numkeypad2.visible=true
                                    numkeypad2.inputField=disvalue
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    id: rectangle67
                    x: 636
                    y: 222
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element73
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        anchors.fill: parent
                        z: 1
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                    }
                }

                Rectangle {
                    id: rectangle68
                    x: 939
                    y: 222
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element74
                        x: -231
                        y: 0
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 0
                        anchors.topMargin: 0
                        font.pixelSize: 30
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        z: 1
                    }
                }

                Rectangle {
                    id: rectangle69
                    x: 636
                    y: 319
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element75
                        x: -231
                        y: 0
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        anchors.leftMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        z: 1
                        anchors.topMargin: 0
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                    }
                }

                Rectangle {
                    id: rectangle70
                    x: 939
                    y: 319
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element76
                        x: -231
                        y: 0
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        anchors.leftMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        z: 1
                        anchors.topMargin: 0
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                    }
                }

                Rectangle {
                    id: rectangle71
                    x: 636
                    y: 416
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element77
                        x: -231
                        y: 0
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        anchors.leftMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        z: 1
                        anchors.topMargin: 0
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                    }
                }

                Rectangle {
                    id: rectangle72
                    x: 939
                    y: 416
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element78
                        x: -231
                        y: 0
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        anchors.leftMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        z: 1
                        anchors.topMargin: 0
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                    }
                }

                Rectangle {
                    id: rectangle73
                    x: 636
                    y: 512
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element79
                        x: -231
                        y: 0
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        anchors.leftMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        z: 1
                        anchors.topMargin: 0
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                    }
                }

                Rectangle {
                    id: rectangle74
                    x: 939
                    y: 512
                    width: 290
                    height: 95
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element80
                        x: -231
                        y: 0
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        anchors.leftMargin: 0
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        z: 1
                        anchors.topMargin: 0
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                    }
                }

                Rectangle {
                    id: rectangle75
                    x: 56
                    y: 94
                    width: 290
                    height: 111
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element66
                        color: "#d5d5d5"
                        text: qsTr("HW Adj.")
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 50
                    }
                }

                Rectangle {
                    id: rectangle76
                    x: 56
                    y: 31
                    width: 1173
                    height: 57
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element65
                        color: "#d5d5d5"
                        text: qsTr("Hardware Adjustments")
                        anchors.fill: parent
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 50
                    }
                }

                Rectangle {
                    id: rectangle77
                    x: 939
                    y: 94
                    width: 290
                    height: 57
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element67
                        color: "#d5d5d5"
                        text: qsTr("Text")
                        anchors.fill: parent
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 50
                    }
                }

                Rectangle {
                    id: rectangle78
                    x: 352
                    y: 94
                    width: 581
                    height: 111
                    color: "#d9d9d9"
                    radius: 8

                    Text {
                        id: element68
                        color: "#004689"
                        text: qsTr("OmniaLab ED+")
                        anchors.fill: parent
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 50
                    }
                }

                Rectangle {
                    id: rectangle79
                    x: 939
                    y: 157
                    width: 290
                    height: 48
                    color: "#d9d9d9"
                    radius: 8
                }

                Rectangle {
                    id: rectangle100
                    x: 46
                    y: 716
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element197
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        anchors.rightMargin: 0
                        anchors.bottomMargin: 0
                        anchors.leftMargin: 0
                        anchors.topMargin: 0
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle101
                    x: 1036
                    y: 717
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element198
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }




                Numkeypad {
                    id: numkeypad2
                    x: 636
                    y: 222
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick23
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "1";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick24
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick25
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick26
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick27
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick28
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick29
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick30
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick31
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick32
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad2.inputField.text.length<5)
                            {
                                numkeypad2.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick33
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad2.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad3
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad2.inputField.text = numkeypad2.inputField.text.substring(0, numkeypad2.inputField.text.length - 1);
                        }
                    }
                }



            }
        }
        //index 9 -> set date time screen
        Item {
            Image {
                id: image56
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image57
                    x: 35
                    y: 33
                    width: 559
                    height: 325
                    source: "IMGSQML/setdate.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: setdatevalue
                        x: 127
                        y: 88
                        width: 414
                        height: 102
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 50

                        MouseArea {
                            id: setdatemouse
                            anchors.fill: parent
                            onClicked: {
                                numkeypad3.visible=true
                                numkeypad3.inputField=setdatevalue
                            }
                        }
                    }

                    Text {
                        id: settimevalue
                        x: 127
                        y: 206
                        width: 414
                        height: 102
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 50
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter

                        MouseArea {
                            id: settimemouse
                            anchors.fill: parent
                            onClicked: {
                                numkeypad3.visible=true
                                numkeypad3.inputField=settimevalue
                            }
                        }
                    }
                }

                Timedisplay {
                    id: timedisplay7
                    x: 1139
                    y: 722
                }

                Datedisplay {
                    id: datedisplay7
                    x: 140
                    y: 715
                    width: 144
                    height: 43
                }

                Image {
                    id: image58
                    x: 47
                    y: 602
                    width: 538
                    height: 100
                    source: "IMGSQML/backbutton.png"
                    fillMode: Image.PreserveAspectFit

                    MouseArea {
                        id: setdatebackmouse
                        anchors.fill: parent
                        onClicked: {
                            stackLayout.currentIndex=3;
                        }
                    }
                }

                Rectangle {
                    id: rectangle102
                    x: 1046
                    y: 720
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element199
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle103
                    x: 47
                    y: 716
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element200
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Numkeypad {
                    id: numkeypad3
                    x: 612
                    y: 33
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick34
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "1";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick35
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "2";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick36
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "3";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick37
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "4";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick38
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "5";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick39
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "6";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick40
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "7";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick41
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "8";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".8";
                            }
                        }

                    }

                    MouseArea {
                        id: oneclick42
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "9";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick43
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad3.inputField.text.length<10 && numkeypad3.inputField.text.length!==2 && numkeypad3.inputField.text.length!==5)
                            {
                                numkeypad3.inputField.text += "0";
                            }else if(numkeypad3.inputField.text.length===2||numkeypad3.inputField.text.length===5)
                            {
                                numkeypad3.inputField.text += ".0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick44
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad3.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad4
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad3.inputField.text = numkeypad3.inputField.text.substring(0, numkeypad3.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 10 -> consumable replacement screen
        Item {
            Image {
                id: image59
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image60
                    x: 514
                    y: 294
                    width: 1216
                    height: 692
                    anchors.verticalCenterOffset: -28
                    anchors.horizontalCenterOffset: 0
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenter: parent.verticalCenter
                    source: "IMGSQML/creplacement.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: filteronevalue
                        x: 285
                        y: 150
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 40

                        MouseArea {
                            id: filterionemouse
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=filteronevalue
                            }
                        }
                    }

                    Text {
                        id: filter2value
                        x: 285
                        y: 207
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter

                        MouseArea {
                            id: filtertwomouse
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=filter2value
                            }
                        }
                    }

                    Text {
                        id: filter3value
                        x: 285
                        y: 264
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter

                        MouseArea {
                            id: mouseArea37
                            anchors.rightMargin: 0
                            anchors.bottomMargin: 0
                            anchors.leftMargin: 0
                            anchors.topMargin: 0
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=filter3value
                            }
                        }
                    }

                    Text {
                        id: filter4value
                        x: 285
                        y: 321
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter

                        MouseArea {
                            id: mouseArea38
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=filter4value
                            }
                        }
                    }

                    Text {
                        id: zero55value
                        x: 904
                        y: 150
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea39
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=244
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=zero55value
                            }
                        }
                    }

                    Text {
                        id: pouvalue
                        x: 904
                        y: 207
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea40
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=244
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=pouvalue
                            }
                        }
                    }

                    Text {
                        id: uvvalue
                        x: 904
                        y: 264
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea41
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=244
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=uvvalue
                            }
                        }
                    }

                    Text {
                        id: pretreatvalue
                        x: 904
                        y: 321
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea42
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=244
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=pretreatvalue
                            }
                        }
                    }

                    Text {
                        id: rocartvalue
                        x: 285
                        y: 462
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea43
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=rocartvalue
                            }
                        }
                    }

                    Text {
                        id: type2cartvalue
                        x: 285
                        y: 519
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea44
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=type2cartvalue
                            }
                        }
                    }

                    Text {
                        id: ventfiltervalue
                        x: 285
                        y: 576
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea45
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=ventfiltervalue
                            }
                        }
                    }

                    Text {
                        id: uv254value
                        x: 285
                        y: 633
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea46
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=639
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=uv254value
                            }
                        }
                    }

                    Text {
                        id: ropumpsvalue
                        x: 904
                        y: 453
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.family: "Arial"
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea47
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=244
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=ropumpsvalue
                            }
                        }
                    }

                    Text {
                        id: recpumpsvalue
                        x: 904
                        y: 519
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea48
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=244
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=recpumpsvalue
                            }
                        }
                    }

                    Text {
                        id: distpumpsvalue
                        x: 904
                        y: 571
                        width: 299
                        height: 51
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 40
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea49
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad4.x=244
                                numkeypad4.y=113
                                numkeypad4.visible=true
                                numkeypad4.inputField=distpumpsvalue
                            }
                        }
                    }

                    MouseArea {
                        id: creplacebackmouse
                        x: 615
                        y: 633
                        width: 601
                        height: 45
                        onClicked: {
                            stackLayout.currentIndex=3;
                        }
                    }
                }

                Datedisplay {
                    id: datedisplay8
                    x: 130
                    y: 724
                    width: 148
                    height: 43
                }

                Timedisplay {
                    id: timedisplay8
                    x: 1134
                    y: 726
                }

                Rectangle {
                    id: rectangle104
                    x: 1041
                    y: 724
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element201
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle105
                    x: 37
                    y: 724
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element202
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Numkeypad {
                    id: numkeypad4
                    x: 639
                    y: 113
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick45
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick46
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick47
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick48
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick49
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick50
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick51
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick52
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick53
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick54
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad4.inputField.text.length<5 )
                            {
                                numkeypad4.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick55
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad4.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad5
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad4.inputField.text = numkeypad4.inputField.text.substring(0, numkeypad4.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 11 -> consumable time setting screen
        Item {
            id: element98
            Image {
                id: image61
                x: 396
                y: 133
                width: 1198
                height: 696
                anchors.verticalCenterOffset: -26
                anchors.horizontalCenterOffset: 1
                anchors.bottomMargin: 79
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.verticalCenter: parent.verticalCenter
                z: 1
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/consumabletime.png"

                Datedisplay {
                    id: datedisplay9
                    x: 98
                    y: 700
                    width: 140
                    height: 43
                }

                Timedisplay {
                    id: timedisplay9
                    x: 1069
                    y: 697
                    width: 121
                    height: 46
                }

                Text {
                    id: filter1ct
                    x: 276
                    y: 153
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize:40

                    MouseArea {
                        id: mouseArea50
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter1ct
                        }
                    }
                }

                Text {
                    id: filter2ct
                    x: 276
                    y: 210
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.pixelSize: 40
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea51
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter2ct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: filter4ct
                    x: 276
                    y: 324
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.pixelSize: 40
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea52
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter4ct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: filter3ct
                    x: 276
                    y: 267
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.pixelSize: 40
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea53
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter3ct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: filter1ctp
                    x: 886
                    y: 153
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.pixelSize: 40
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea54
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=244
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter1ctp
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: filter2ctp
                    x: 886
                    y: 210
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea55
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=244
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter2ctp
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: filter4ctp
                    x: 886
                    y: 324
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea56
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=244
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter4ctp
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: filter3ctp
                    x: 886
                    y: 267
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea57
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=244
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=filter3ctp
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: rocartct
                    x: 276
                    y: 456
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.pixelSize: 40
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea58
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=rocartct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: type2ct
                    x: 276
                    y: 513
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea59
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=type2ct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: uv254ct
                    x: 276
                    y: 627
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea60
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=uv254ct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: ventct
                    x: 276
                    y: 570
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea61
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=639
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=ventct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: roct
                    x: 886
                    y: 456
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.pixelSize: 40
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea62
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=244
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=roct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: recct
                    x: 886
                    y: 513
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea63
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=244
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=recct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: distct
                    x: 886
                    y: 570
                    width: 296
                    height: 51
                    color: "#004689"
                    text: qsTr("")
                    font.bold: true
                    font.family: "Arial"
                    font.pixelSize: 40
                    MouseArea {
                        id: mouseArea65
                        anchors.fill: parent
                        onClicked: {
                            numkeypad5.x=244
                            numkeypad5.y=113
                            numkeypad5.visible=true
                            numkeypad5.inputField=distct
                        }
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                MouseArea {
                    id: timebackmouse
                    x: 599
                    y: 627
                    width: 591
                    height: 59
                    onClicked: {
                        stackLayout.currentIndex=3;
                    }
                }

                Rectangle {
                    id: rectangle107
                    x: 950
                    y: 693
                    width: 113
                    height: 50
                    color: "#004689"
                    radius: 8

                    Text {
                        id: element204
                        color: "#ffffff"
                        text: qsTr("Time")
                        font.bold: true
                        font.family: "Arial"
                        anchors.fill: parent
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }
                }
            }

            Image {
                id: image62
                anchors.fill: parent
                z: -1
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"
            }

            Rectangle {
                id: rectangle106
                x: 42
                y: 727
                width: 93
                height: 42
                color: "#004689"
                radius: 8

                Text {
                    id: element203
                    color: "#ffffff"
                    text: qsTr("Date")
                    font.bold: true
                    font.family: "Arial"
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    anchors.fill: parent
                    font.pixelSize: 30
                }
            }
        }
        //index 12 -> daily report , time report (full) screen
        Item {
            Image {
                id: image63
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Datedisplay {
                    id: datedisplay10
                    x: 140
                    y: 716
                    width: 148
                    height: 43
                }

                Timedisplay {
                    id: timedisplay10
                    x: 1128
                    y: 719
                }

                Image {
                    id: image64
                    x: 42
                    y: 29
                    width: 591
                    height: 573
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/dailyreport.png"

                    Text {
                        id: element113
                        x: 167
                        y: 90
                        width: 416
                        height: 89
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea66
                            anchors.fill: parent
                        }
                    }

                    Text {
                        id: element116
                        x: 169
                        y: 185
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea68
                            anchors.fill: parent
                        }
                    }

                    Text {
                        id: element117
                        x: 169
                        y: 373
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea69
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element118
                        x: 169
                        y: 477
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea70
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element119
                        x: 169
                        y: 279
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea71
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Image {
                    id: image65
                    x: 645
                    y: 24
                    width: 583
                    height: 579
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/timereport.png"

                    Text {
                        id: element115
                        x: 159
                        y: 94
                        width: 416
                        height: 89
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea67
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element120
                        x: 169
                        y: 185
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea72
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element121
                        x: 169
                        y: 373
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 30
                        MouseArea {
                            id: mouseArea73
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element122
                        x: 169
                        y: 477
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 30
                        MouseArea {
                            id: mouseArea74
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element123
                        x: 169
                        y: 279
                        width: 280
                        height: 88
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 30
                        MouseArea {
                            id: mouseArea75
                            anchors.fill: parent
                        }
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Image {
                    id: image78
                    x: 42
                    y: 608
                    width: 465
                    height: 90
                    source: "IMGSQML/backbutton.png"
                    fillMode: Image.PreserveAspectFit

                    MouseArea {
                        id: reportbackmouse
                        anchors.fill: parent
                        onClicked: {
                            stackLayout.currentIndex=3;
                        }
                    }
                }

                Rectangle {
                    id: rectangle108
                    x: 1035
                    y: 716
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element205
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle109
                    x: 47
                    y: 716
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element206
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }
            }
        }
        //index 13 -> daily report , time report (small) screen
        Item {
            Image {
                id: image66
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image67
                    x: 44
                    y: 0
                    width: 577
                    height: 423
                    source: "IMGSQML/dailyerror.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: element125
                        x: 160
                        y: 119
                        width: 409
                        height: 89
                        color: "#004689"
                        text: qsTr("Text")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }

                    Text {
                        id: element126
                        x: 160
                        y: 214
                        width: 280
                        height: 89
                        color: "#004689"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Image {
                    id: image68
                    x: 594
                    y: 33
                    width: 685
                    height: 464
                    source: "IMGSQML/timeerror.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: element128
                        x: 212
                        y: 182
                        width: 280
                        height: 89
                        color: "#004689"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element127
                        x: 212
                        y: 87
                        width: 409
                        height: 89
                        color: "#004689"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element129
                        x: 212
                        y: 277
                        width: 280
                        height: 89
                        color: "#004689"
                        text: qsTr("Text")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                }

                Timedisplay {
                    id: timedisplay11
                    x: 1128
                    y: 718
                }

                Datedisplay {
                    id: datedisplay11
                    x: 146
                    y: 716
                    width: 140
                    height: 43
                }

                Image {
                    id: image79
                    x: 44
                    y: 596
                    width: 442
                    height: 100
                    source: "IMGSQML/backbutton.png"
                    fillMode: Image.PreserveAspectFit

                    MouseArea {
                        id: errorhistoryback
                        anchors.fill: parent
                        onClicked: {
                            stackLayout.currentIndex=3;
                        }
                    }
                }

                Rectangle {
                    id: rectangle110
                    x: 1035
                    y: 716
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element207
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle111
                    x: 47
                    y: 716
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element208
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }
            }
        }
        //index 14 -> conductivity , temperature screen
        Item {
            Image {
                id: image69
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image70
                    x: 38
                    y: 43
                    width: 1198
                    height: 584
                    source: "IMGSQML/conductivitytemp.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: feedwaterc
                        x: 282
                        y: 75
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea76
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=639
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=feedwaterc
                            }
                        }
                    }

                    Text {
                        id: rowaterc
                        x: 282
                        y: 174
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea77
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=639
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=rowaterc
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: typeiic
                        x: 282
                        y: 275
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea78
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=639
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=typeiic
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: tankc
                        x: 282
                        y: 375
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea79
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=639
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=tankc
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: typeic
                        x: 282
                        y: 479
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea80
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=639
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=typeic
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: feedwatert
                        x: 887
                        y: 75
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea81
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=244
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=feedwatert
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: rot
                        x: 887
                        y: 174
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea82
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=244
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=rot
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: typeit
                        x: 887
                        y: 479
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea83
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=244
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=typeit
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: tankt
                        x: 887
                        y: 375
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea84
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=244
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=tankt
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: typeiit
                        x: 887
                        y: 275
                        width: 303
                        height: 45
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea85
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad6.x=244
                                numkeypad6.y=113
                                numkeypad6.visible=true
                                numkeypad6.inputField=typeiit
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element140
                        x: 282
                        y: 126
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }

                    Text {
                        id: element141
                        x: 282
                        y: 225
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element142
                        x: 282
                        y: 327
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element143
                        x: 887
                        y: 530
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element144
                        x: 887
                        y: 426
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element145
                        x: 887
                        y: 327
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element146
                        x: 887
                        y: 227
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element147
                        x: 887
                        y: 126
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element148
                        x: 282
                        y: 522
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element149
                        x: 282
                        y: 426
                        width: 303
                        height: 42
                        color: "#004689"
                        text: qsTr("")
                        font.pixelSize: 30
                        font.family: "Arial"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Image {
                        id: image80
                        x: 0
                        y: 583
                        width: 498
                        height: 86
                        source: "IMGSQML/backbutton.png"
                        fillMode: Image.PreserveAspectFit

                        MouseArea {
                            id: tempback
                            anchors.fill: parent
                            onClicked: {
                                stackLayout.currentIndex=3;
                            }
                        }
                    }
                }

                Timedisplay {
                    id: timedisplay12
                    x: 1136
                    y: 721
                }

                Datedisplay {
                    id: datedisplay12
                    x: 131
                    y: 719
                    width: 128
                    height: 43
                }

                Rectangle {
                    id: rectangle112
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element209
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle113
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element210
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Numkeypad {
                    id: numkeypad6
                    x: 639
                    y: 113
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick67
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick68
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick69
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick70
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick71
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick72
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick73
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick74
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick75
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick76
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad6.inputField.text.length<5 )
                            {
                                numkeypad6.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick77
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {

                            numkeypad6.visible=false

                        }
                    }

                    MouseArea {
                        id: backspacekeypad7
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad6.inputField.text = numkeypad6.inputField.text.substring(0, numkeypad6.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 15 -> hardware test screen
        Item {
            Image {
                id: image71
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image72
                    x: 46
                    y: 107
                    width: 641
                    height: 413
                    source: "IMGSQML/hwtest1.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: rohw
                        x: 325
                        y: 8
                        width: 302
                        height: 93
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea86
                            anchors.fill: parent
                            onClicked:
                            {

                                numkeypad7.visible=true
                                numkeypad7.inputField=rohw
                            }
                        }
                    }
                }

                Image {
                    id: image73
                    x: 766
                    y: 107
                    width: 474
                    height: 553
                    source: "IMGSQML/hwtest2.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: element154
                        x: 307
                        y: 0
                        width: 159
                        height: 90
                        color: "#004689"
                        text: qsTr("Y")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea90
                            anchors.fill: parent
                            onClicked: {
                                if (element154.text === "Y") {
                                    element154.text = "N";
                                } else {
                                    element154.text = "Y";
                                }
                            }
                        }
                    }

                    Text {
                        id: element155
                        x: 306
                        y: 88
                        width: 159
                        height: 90
                        color: "#004689"
                        text: qsTr("Y")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea91
                            anchors.fill: parent
                            onClicked: {
                                if (element155.text === "Y") {
                                    element155.text = "N";
                                } else {
                                    element155.text = "Y";
                                }
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element156
                        x: 306
                        y: 177
                        width: 159
                        height: 90
                        color: "#004689"
                        text: qsTr("Y")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea92
                            anchors.fill: parent
                            onClicked: {
                                if (element156.text === "Y") {
                                    element156.text = "N";
                                } else {
                                    element156.text = "Y";
                                }
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element157
                        x: 309
                        y: 273
                        width: 159
                        height: 90
                        color: "#004689"
                        text: qsTr("Y")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea93
                            anchors.fill: parent
                            onClicked: {
                                if (element157.text === "Y") {
                                    element157.text = "N";
                                } else {
                                    element157.text = "Y";
                                }
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element158
                        x: 306
                        y: 361
                        width: 159
                        height: 90
                        color: "#004689"
                        text: qsTr("Y")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea94
                            anchors.fill: parent
                            onClicked: {
                                if (element158.text === "Y") {
                                    element158.text = "N";
                                } else {
                                    element158.text = "Y";
                                }
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    Text {
                        id: element159
                        x: 306
                        y: 457
                        width: 159
                        height: 90
                        color: "#004689"
                        text: qsTr("Y")
                        font.pixelSize: 30
                        font.family: "Arial"
                        MouseArea {
                            id: mouseArea95
                            anchors.fill: parent
                            onClicked: {
                                if (element159.text === "Y") {
                                    element159.text = "N";
                                } else {
                                    element159.text = "Y";
                                }
                            }
                        }
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Timedisplay {
                    id: timedisplay13
                    x: 1136
                    y: 721
                }

                Datedisplay {
                    id: datedisplay13
                    x: 131
                    y: 719
                    width: 144
                    height: 43
                }

                Rectangle {
                    id: rectangle80
                    x: 46
                    y: 34
                    width: 1194
                    height: 67
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element124
                        color: "#d5d5d5"
                        text: qsTr("Hardware Test")
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.bold: true
                        font.family: "Arial"
                        font.pixelSize: 50
                    }
                }

                Text {
                    id: edihw
                    x: 374
                    y: 407
                    width: 302
                    height: 93
                    color: "#004689"
                    text: qsTr("")
                    font.pixelSize: 30
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea87
                        anchors.fill: parent
                        onClicked:
                        {

                            numkeypad7.visible=true
                            numkeypad7.inputField=edihw
                        }
                    }
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: dishw
                    x: 374
                    y: 308
                    width: 302
                    height: 93
                    color: "#004689"
                    text: qsTr("")
                    font.pixelSize: 30
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea88
                        anchors.fill: parent
                        onClicked:
                        {

                            numkeypad7.visible=true
                            numkeypad7.inputField=dishw
                        }
                    }
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Text {
                    id: rechw
                    x: 374
                    y: 209
                    width: 302
                    height: 93
                    color: "#004689"
                    text: qsTr("")
                    font.pixelSize: 30
                    font.family: "Arial"
                    MouseArea {
                        id: mouseArea89
                        anchors.fill: parent
                        onClicked:
                        {

                            numkeypad7.visible=true
                            numkeypad7.inputField=rechw
                        }

                    }
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }

                Image {
                    id: image81
                    x: 46
                    y: 592
                    width: 510
                    height: 100
                    source: "IMGSQML/backbutton.png"
                    fillMode: Image.PreserveAspectFit

                    MouseArea {
                        id: hwtestback
                        anchors.fill: parent
                        onClicked: {
                            stackLayout.currentIndex=3;
                        }
                    }
                }

                Rectangle {
                    id: rectangle114
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element211
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle115
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element212
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Numkeypad {
                    id: numkeypad7
                    x: 766
                    y: 107
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick78
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick79
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick80
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick81
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick82
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick83
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick84
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick85
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick86
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick87
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad7.inputField.text.length<5)
                            {
                                numkeypad7.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick88
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad7.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad8
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad7.inputField.text = numkeypad7.inputField.text.substring(0, numkeypad7.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 16 -> volume calibration screen
        Item {
            Image {
                id: image74
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image75
                    x: 43
                    y: 20
                    width: 1198
                    height: 600
                    source: "IMGSQML/volcalibnew.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: ml100
                        x: 284
                        y: 79
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea96
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=651
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml100
                            }
                        }
                    }

                    Image {
                        id: image82
                        x: 0
                        y: 586
                        width: 485
                        height: 84
                        source: "IMGSQML/backbutton.png"
                        fillMode: Image.PreserveAspectFit

                        MouseArea {
                            id: volumeback
                            anchors.fill: parent
                            onClicked: {
                                stackLayout.currentIndex=3;
                            }
                        }
                    }

                    Text {
                        id: ml200
                        x: 279
                        y: 187
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea106
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=651
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml200
                            }
                        }
                    }

                    Text {
                        id: ml300
                        x: 279
                        y: 283
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea107
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=651
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml300
                            }
                        }
                    }

                    Text {
                        id: ml400
                        x: 279
                        y: 378
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea108
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=651
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml400
                            }
                        }
                    }

                    Text {
                        id: ml500
                        x: 279
                        y: 482
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea109
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=651
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml500
                            }
                        }
                    }

                    Text {
                        id: ml600
                        x: 885
                        y: 187
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea110
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=255
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml600
                            }
                        }
                    }

                    Text {
                        id: ml700
                        x: 885
                        y: 283
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea111
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=255
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml700
                            }
                        }
                    }

                    Text {
                        id: ml800
                        x: 885
                        y: 378
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea112
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=255
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml800
                            }
                        }
                    }

                    Text {
                        id: ml900
                        x: 885
                        y: 482
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea113
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=255
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml900
                            }
                        }
                    }

                    Text {
                        id: ml1000
                        x: 885
                        y: 84
                        width: 305
                        height: 98
                        color: "#004689"
                        text: qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            id: mouseArea114
                            anchors.fill: parent
                            onClicked:
                            {
                                numkeypad8.x=255
                                numkeypad8.y=102
                                numkeypad8.visible=true
                                numkeypad8.inputField=ml1000
                            }
                        }
                    }
                }

                Datedisplay {
                    id: datedisplay14
                    x: 131
                    y: 719
                    width: 144
                    height: 43
                }

                Timedisplay {
                    id: timedisplay14
                    x: 1136
                    y: 719
                }

                Rectangle {
                    id: rectangle116
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element222
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle117
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element223
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Numkeypad {
                    id: numkeypad8
                    x: 651
                    y: 102
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick89
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick90
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick91
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick92
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick93
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick94
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick95
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick96
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick97
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick98
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad8.inputField.text.length<5)
                            {
                                numkeypad8.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick99
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad8.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad9
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad8.inputField.text = numkeypad8.inputField.text.substring(0, numkeypad8.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 17 -> tank calibration screen
        Item {
            Image {
                id: image76
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image77
                    x: 34
                    y: 35
                    width: 627
                    height: 580
                    source: "IMGSQML/levelcalib.png"
                    fillMode: Image.PreserveAspectFit

                    Image {
                        id: image83
                        x: 8
                        y: 573
                        width: 444
                        height: 100
                        source: "IMGSQML/backbutton.png"
                        fillMode: Image.PreserveAspectFit

                        MouseArea {
                            id: levelbackmouse
                            anchors.fill: parent
                            onClicked: {
                                //Parse the text properties as integers
                                tankrectangle.radius=8
                                if((parseInt(percent0.text)< parseInt(percent100.text)))
                                {
                                    tankvalue = parseInt(percent100.text) - parseInt(percent0.text);
                                    tankvalue=tankvalue/100
                                    console.log("The value of tankvalue before is:", tankvalue);

                                    tankvalue=(parseInt(actual.text)-parseInt(percent0.text))/tankvalue

                                    if(tankvalue<=100)
                                    {


                                        tankrectangle.height = 428 * (tankvalue / 100);
                                        // percentdisplay.text=tankvalue+"%"
                                    }else if(tankvalue>100 && tankvalue<=109)
                                    {   tankrectangle.color="red";
                                        tankrectangle.height = 428;
                                        // percentdisplay.text=tankvalue+"%"

                                    }else
                                    {
                                        tankrectangle.height =428;
                                        tankrectangle.color="red";
                                        // percentdisplay.text="TOVER"
                                    }


                                    console.log("The value of tankvalue is:", tankvalue);
                                    console.log("The value of tankfill is:", percentdisplay.text);
                                    console.log("The value of tankheight is:",tankrectangle.height);
                                }else
                                {
                                    // percentdisplay.text="Error 100% < 0%"
                                }

                                // Use tankvalue as needed
                                stackLayout.currentIndex = 3;
                                level.saveLvelSettings();
                            }
                        }

                    }

                    Text {
                        id: percent100
                        x: 195
                        y: 90
                        width: 410
                        height: 112
                        color: "#004689"
                        text: level.levelFull//qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 40
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter

                        function onValueAccepted() {
                            level.setLevelFull(percent100.text);
                            percent100.text = level.levelFull;
                        }

                        MouseArea {
                            id: mouseArea115
                            anchors.fill: parent
                            onClicked: {
                                numkeypad9.visible=true
                                numkeypad9.inputField=percent100
                            }
                        }
                    }

                    Text {
                        id: percent0
                        x: 195
                        y: 208
                        width: 410
                        height: 112
                        color: "#004689"
                        text: level.levelEmpty//qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 40
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter

                        function onValueAccepted() {
                            level.setLevelEmpty(percent0.text);
                            percent0.text = level.levelEmpty;
                        }

                        MouseArea {
                            id: mouseArea116
                            anchors.fill: parent
                            onClicked: {
                                numkeypad9.visible=true
                                numkeypad9.inputField=percent0
                            }
                        }
                    }

                    Text {
                        id: actual
                        x: 195
                        y: 333
                        width: 410
                        height: 112
                        color: "#004689"
                        text: level.levelRaw //qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 40
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter

                        function onValueAccepted() {
                            // level.setLevelRaw(actual.text);
                            actual.text = level.levelRaw;
                        }

                        MouseArea {
                            id: mouseArea117
                            anchors.fill: parent
                            onClicked: {
                                numkeypad9.visible=true
                                numkeypad9.inputField=actual
                            }
                        }
                    }

                    Text {
                        id: tover
                        x: 195
                        y: 455
                        width: 410
                        height: 112
                        color: "#004689"
                        text: level.levelOverFlow //qsTr("")
                        font.family: "Arial"
                        font.pixelSize: 40
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter

                        function onValueAccepted() {
                            level.setLevelOverFlow(tover.text);
                            tover.text = level.levelOverFlow;
                        }

                        MouseArea {
                            id: mouseArea118
                            anchors.fill: parent
                            onClicked: {
                                numkeypad9.visible=true
                                numkeypad9.inputField=tover
                            }
                        }
                    }
                }

                Datedisplay {
                    id: datedisplay15
                    x: 131
                    y: 719
                    width: 136
                    height: 43
                }

                Timedisplay {
                    id: timedisplay15
                    x: 1136
                    y: 721
                }

                Rectangle {
                    id: rectangle118
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element228
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle119
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element229
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Numkeypad {
                    id: numkeypad9
                    x: 667
                    y: 35
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick100
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick101
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick102
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick103
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick104
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick105
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick106
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick107
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick108
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick109
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad9.inputField.text.length<5)
                            {
                                numkeypad9.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick110
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad9.visible=false
                            numkeypad9.inputField.onValueAccepted();
                        }
                    }

                    MouseArea {
                        id: backspacekeypad10
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad9.inputField.text = numkeypad9.inputField.text.substring(0, numkeypad9.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 18 -> user settings , limits, cosumables, screen
        Item {
            Image {
                id: image84
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Image {
                    id: image85
                    x: 37
                    y: 26
                    width: 1206
                    height: 681
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/User Settings Home.png"

                    MouseArea {
                        id: typeonemouse
                        x: 8
                        y: 168
                        width: 587
                        height: 59
                        onClicked: {
                            stackLayout.currentIndex=22;
                        }
                    }

                    MouseArea {
                        id: typeonemouse1
                        x: 611
                        y: 168
                        width: 587
                        height: 59
                    }

                    MouseArea {
                        id: typetwomouse
                        x: 8
                        y: 244
                        width: 587
                        height: 59
                        onClicked: {
                            stackLayout.currentIndex=21;
                        }
                    }

                    MouseArea {
                        id: levelmouse3
                        x: 8
                        y: 324
                        width: 587
                        height: 59
                        onClicked: {
                            stackLayout.currentIndex=20;
                        }
                    }

                    MouseArea {
                        id: recirculationusermouse
                        x: 8
                        y: 396
                        width: 587
                        height: 59
                        onClicked: {
                            stackLayout.currentIndex=19;
                        }

                    }

                    MouseArea {
                        id: userbackmouse
                        x: 8
                        y: 573
                        width: 587
                        height: 100
                        onClicked: {
                            stackLayout.currentIndex=0;
                        }
                    }
                }

                Datedisplay {
                    id: datedisplay16
                    x: 131
                    y: 719
                    width: 146
                    height: 43
                }

                Timedisplay {
                    id: timedisplay16
                    x: 1136
                    y: 721
                }

                Rectangle {
                    id: rectangle120
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element230
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle121
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element231
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }
            }
        }
        //index 19 -> user settings, reserculation screen
        Item {
            Image {
                id: image86
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Image {
                    id: image87
                    x: 37
                    y: 26
                    width: 1199
                    height: 462
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/User Settings Recirculation.png"

                    Text {
                        id: runvalue
                        x: 145
                        y: 168
                        width: 292
                        height: 81
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea16
                            anchors.fill: parent
                            onClicked: {
                                numkeypad10.visible=true
                                numkeypad10.inputField=runvalue
                            }
                        }
                    }

                    Text {
                        id: pausevalue
                        x: 145
                        y: 261
                        width: 292
                        height: 81
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"

                        MouseArea {
                            id: mouseArea64
                            anchors.fill: parent
                            onClicked: {
                                numkeypad10.visible=true
                                numkeypad10.inputField=pausevalue
                            }
                        }
                    }

                    MouseArea {
                        id: userreback
                        x: 8
                        y: 354
                        width: 429
                        height: 100
                        onClicked: {
                            stackLayout.currentIndex=18
                        }
                    }
                }

                Rectangle {
                    id: rectangle122
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element232
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle123
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element233
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Datedisplay {
                    id: datedisplay19
                    x: 131
                    y: 721
                    width: 128
                    height: 43
                }

                Timedisplay {
                    id: timedisplay19
                    x: 1136
                    y: 721
                }

                Numkeypad {
                    id: numkeypad10
                    x: 666
                    y: 119
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick111
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick112
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick113
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick114
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick115
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick116
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick117
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick118
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick119
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick120
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad10.inputField.text.length<3)
                            {
                                numkeypad10.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick121
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad10.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad11
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad10.inputField.text = numkeypad10.inputField.text.substring(0, numkeypad10.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 20 -> user settings, tank settings screen
        Item {
            Image {
                id: image89
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image90
                    x: 37
                    y: 26
                    width: 1199
                    height: 542
                    source: "IMGSQML/User Settings Level.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: full
                        x: 169
                        y: 155
                        width: 205
                        height: 89
                        color: "#004689"
                        text: level.levelMax //qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        function onValueAccepted() {
                            level.setLevelMax(full.text);
                            full.text = level.levelMax;
                        }

                        MouseArea {
                            id: mouseArea97
                            anchors.fill: parent
                            onClicked: {
                                numkeypad11.visible=true
                                numkeypad11.inputField=full
                            }
                        }
                    }

                    Text {
                        id: dry
                        x: 169
                        y: 345
                        width: 205
                        height: 89
                        color: "#004689"
                        text: level.levelMin //qsTr("")
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"

                        function onValueAccepted() {
                            level.setLevelMin(dry.text);
                            dry.text = level.levelMin;
                        }

                        MouseArea {
                            id: mouseArea99
                            anchors.fill: parent
                            onClicked: {
                                numkeypad11.visible=true
                                numkeypad11.inputField=dry
                            }
                        }
                    }

                    Text {
                        id: empty
                        x: 169
                        y: 250
                        width: 205
                        height: 89
                        color: "#004689"
                        text: level.levelStart //qsTr("")
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"

                        function onValueAccepted() {
                            level.setLevelStart(empty.text);
                            empty.text = level.levelStart;
                        }

                        MouseArea {
                            id: mouseArea98
                            anchors.fill: parent
                            onClicked: {
                                numkeypad11.visible=true
                                numkeypad11.inputField=empty
                            }
                        }
                    }

                    MouseArea {
                        id: usertankback
                        x: 20
                        y: 442
                        width: 354
                        height: 100
                        onClicked: {
                            level.saveLvelSettings();
                            stackLayout.currentIndex=18
                        }
                    }
                }

                Rectangle {
                    id: rectangle124
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element234
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle125
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element235
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Datedisplay {
                    id: datedisplay20
                    x: 138
                    y: 719
                    width: 130
                    height: 43
                }

                Timedisplay {
                    id: timedisplay20
                    x: 1136
                    y: 721
                }

                Numkeypad {
                    id: numkeypad11
                    x: 666
                    y: 119
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick122
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick123
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick124
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick125
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick126
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick127
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick128
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick129
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick130
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick131
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad11.inputField.text.length<3)
                            {
                                numkeypad11.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick132
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad11.inputField.onValueAccepted()
                            numkeypad11.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad12
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad11.inputField.text = numkeypad11.inputField.text.substring(0, numkeypad11.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 21 -> user settings, type 2 screen
        Item {
            Image {
                id: image91
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image88
                    x: 37
                    y: 26
                    width: 1204
                    height: 645
                    source: "IMGSQML/User Settings Type II.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: feedwatert2
                        x: 190
                        y: 157
                        width: 335
                        height: 86
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea100
                            anchors.fill: parent
                            onClicked: {
                                numkeypad12.visible=true
                                numkeypad12.inputField=feedwatert2
                            }
                        }
                    }

                    Text {
                        id: rot2
                        x: 190
                        y: 252
                        width: 335
                        height: 86
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"

                        MouseArea {
                            id: mouseArea101
                            anchors.fill: parent
                            onClicked: {
                                numkeypad12.visible=true
                                numkeypad12.inputField=rot2
                            }

                        }
                    }

                    Text {
                        id: edit2
                        x: 190
                        y: 344
                        width: 335
                        height: 86
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"

                        MouseArea {
                            id: mouseArea102
                            anchors.fill: parent
                            onClicked: {
                                numkeypad12.visible=true
                                numkeypad12.inputField=edit2
                            }
                        }
                    }

                    Text {
                        id: tankt2
                        x: 190
                        y: 447
                        width: 335
                        height: 86
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"

                        MouseArea {
                            id: mouseArea103
                            anchors.fill: parent
                            onClicked: {
                                numkeypad12.visible=true
                                numkeypad12.inputField=tankt2
                            }
                        }
                    }

                    MouseArea {
                        id: usertype2back
                        x: 18
                        y: 545
                        width: 507
                        height: 100
                        onClicked: {
                            stackLayout.currentIndex=18
                        }
                    }
                }

                Rectangle {
                    id: rectangle126
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element236
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle127
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element237
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Datedisplay {
                    id: datedisplay21
                    x: 131
                    y: 719
                    width: 128
                    height: 43
                }

                Timedisplay {
                    id: timedisplay21
                    x: 1141
                    y: 721
                }

                Numkeypad {
                    id: numkeypad12
                    x: 666
                    y: 119
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick133
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "1";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick134
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "2";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick135
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "3";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick136
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "4";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick137
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "5";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick138
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "6";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick139
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "7";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick140
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "8";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick141
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "9";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick142
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad12.inputField.text.length<5)
                            {
                                numkeypad12.inputField.text += "0";
                            }
                        }
                    }

                    MouseArea {
                        id: oneclick143
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad12.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad13
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad12.inputField.text = numkeypad12.inputField.text.substring(0, numkeypad12.inputField.text.length - 1);

                        }
                    }
                }
            }
        }
        //index 22 -> user settings, type 1 screen
        Item {
            Image {
                id: image92
                anchors.fill: parent
                source: "IMGSQML/BG.png"
                fillMode: Image.PreserveAspectFit

                Image {
                    id: image93
                    x: 37
                    y: 26
                    width: 1203
                    height: 454
                    source: "IMGSQML/User Settings Type I.png"
                    fillMode: Image.PreserveAspectFit

                    Text {
                        id: pout1
                        x: 146
                        y: 162
                        width: 292
                        height: 85
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30

                        MouseArea {
                            id: mouseArea104
                            anchors.fill: parent
                            onClicked: {
                                numkeypad13.visible=true
                                numkeypad13.inputField=pout1
                            }
                        }
                    }

                    Text {
                        id: poutt2
                        x: 146
                        y: 253
                        width: 292
                        height: 85
                        color: "#004689"
                        text: qsTr("")
                        font.bold: true
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                        font.family: "Arial"

                        MouseArea {
                            id: mouseArea105
                            anchors.fill: parent
                            onClicked: {
                                numkeypad13.visible=true
                                numkeypad13.inputField=poutt2
                            }
                        }
                    }

                    MouseArea {
                        id: typeoneback
                        x: 8
                        y: 347
                        width: 430
                        height: 92
                        onClicked: {
                            stackLayout.currentIndex=18
                        }
                    }
                }

                Datedisplay {
                    id: datedisplay17
                    x: 131
                    y: 719
                    width: 140
                    height: 43
                }

                Timedisplay {
                    id: timedisplay17
                    x: 1135
                    y: 721
                }

                Rectangle {
                    id: rectangle128
                    x: 1043
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element238
                        color: "#f5f5f5"
                        text: qsTr("Time")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Rectangle {
                    id: rectangle129
                    x: 38
                    y: 719
                    width: 87
                    height: 43
                    color: "#004689"
                    radius: 8
                    Text {
                        id: element239
                        color: "#f5f5f5"
                        text: qsTr("Date")
                        font.family: "Arial"
                        font.pixelSize: 30
                        verticalAlignment: Text.AlignVCenter
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                    }
                }

                Numkeypad {
                    id: numkeypad13
                    x: 666
                    y: 119
                    visible: false
                    property var inputField: null

                    function setText(text) {
                        if (inputField !== null && text !== undefined) {
                            if (inputField.text.length < 5) {
                                inputField.text += text;
                            }
                        }
                    }
                    MouseArea {
                        id: oneclick144
                        x: 16
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "1";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick145
                        x: 138
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "2";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick146
                        x: 254
                        y: 0
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "3";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick147
                        x: 21
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "4";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick148
                        x: 136
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "5";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick149
                        x: 254
                        y: 118
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "6";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick150
                        x: 16
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "7";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick151
                        x: 136
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "8";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick152
                        x: 254
                        y: 224
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "9";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick153
                        x: 16
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            if(numkeypad13.inputField.text.length<5)
                            {
                                numkeypad13.inputField.text += "0";
                            }

                        }
                    }

                    MouseArea {
                        id: oneclick154
                        x: 254
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad13.visible=false
                        }
                    }

                    MouseArea {
                        id: backspacekeypad14
                        x: 136
                        y: 342
                        width: 100
                        height: 100
                        onClicked: {
                            numkeypad13.inputField.text = numkeypad13.inputField.text.substring(0, numkeypad13.inputField.text.length - 1);
                        }
                    }
                }
            }
        }
        //index 23 -> keypad
        Numkeypad {
            id: numkeypad5
            x: 639
            y: 113
            visible: false
            property var inputField: null

            function setText(text) {
                if (inputField !== null && text !== undefined) {
                    if (inputField.text.length < 5) {
                        inputField.text += text;
                    }
                }
            }
            MouseArea {
                id: oneclick56
                x: 16
                y: 0
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "1";
                    }
                }
            }

            MouseArea {
                id: oneclick57
                x: 138
                y: 0
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "2";
                    }
                }
            }

            MouseArea {
                id: oneclick58
                x: 254
                y: 0
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "3";
                    }
                }
            }

            MouseArea {
                id: oneclick59
                x: 21
                y: 118
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "4";
                    }
                }
            }

            MouseArea {
                id: oneclick60
                x: 136
                y: 118
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "5";
                    }
                }
            }

            MouseArea {
                id: oneclick61
                x: 254
                y: 118
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "6";
                    }
                }
            }

            MouseArea {
                id: oneclick62
                x: 16
                y: 224
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "7";
                    }
                }
            }

            MouseArea {
                id: oneclick63
                x: 136
                y: 224
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "8";
                    }
                }
            }

            MouseArea {
                id: oneclick64
                x: 254
                y: 224
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "9";
                    }
                }
            }

            MouseArea {
                id: oneclick65
                x: 16
                y: 342
                width: 100
                height: 100
                onClicked: {
                    if(numkeypad5.inputField.text.length<5 )
                    {
                        numkeypad5.inputField.text += "0";
                    }
                }
            }

            MouseArea {
                id: oneclick66
                x: 254
                y: 342
                width: 100
                height: 100
                onClicked: {
                    numkeypad5.visible=false
                }
            }

            MouseArea {
                id: backspacekeypad6
                x: 136
                y: 342
                width: 100
                height: 100
                onClicked: {
                    numkeypad5.inputField.text = numkeypad5.inputField.text.substring(0, numkeypad5.inputField.text.length - 1);

                }
            }
        }
        //index 24 -> warning 1 screen
        Item {
            Image {
                id: image96
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Rectangle {
                    id: rectangle130
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8

                    Text {
                        id: element26
                        color: "#ffffff"
                        text: qsTr("Warning")
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        anchors.fill: parent
                        font.pixelSize: 50
                    }
                }

                Image {
                    id: image97
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error1.png"
                }

                Rectangle {
                    id: rectangle133
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element56
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
            }
        }
        //index 25 -> warning 2 screen
        Item {
            Image {
                id: image98
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle131
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    z: 1
                    Text {
                        id: element28
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image99
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error2.png"
                }

                Rectangle {
                    id: rectangle132
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8

                    Text {
                        id: element55
                        color: "#004689"
                        text: qsTr("OK")
                        anchors.fill: parent
                        font.bold: true
                        font.family: "Arial"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 30
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 26 -> warning 3 screen
        Item {
            Image {
                id: image100
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle134
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element57
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image101
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error3.png"
                }

                Rectangle {
                    id: rectangle135
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element59
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 27 -> warning 4 screen
        Item {
            Image {
                id: image102
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle136
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element69
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image103
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error4.png"
                }

                Rectangle {
                    id: rectangle137
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element70
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 28 -> warning 5 screen
        Item {
            Image {
                id: image104
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle138
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element71
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image105
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error5.png"
                }

                Rectangle {
                    id: rectangle139
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element72
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 29 -> warning 6 screen
        Item {
            Image {
                id: image106
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle140
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element81
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image107
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error6.png"
                }

                Rectangle {
                    id: rectangle141
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element82
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 30 -> warning 7 screen
        Item {
            Image {
                id: image108
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle142
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element83
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image109
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error7.png"
                }

                Rectangle {
                    id: rectangle143
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element84
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 31 -> warning 8 screen
        Item {
            Image {
                id: image110
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle144
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element85
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image111
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error8.png"
                }

                Rectangle {
                    id: rectangle145
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element86
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 32 -> warning 9 screen
        Item {
            Image {
                id: image112
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle146
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element87
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image113
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error9.png"
                }

                Rectangle {
                    id: rectangle147
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element88
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 33 -> warning 10 screen
        Item {
            Image {
                id: image114
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle148
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element89
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image115
                    x: 101
                    y: 152
                    width: 1071
                    height: 512
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error10.png"
                }

                Rectangle {
                    id: rectangle149
                    x: 499
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element90
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 34 -> warning 11 screen
        Item {
            Image {
                id: image116
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle150
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element91
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image117
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error11.png"
                }

                Rectangle {
                    id: rectangle151
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element92
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 35 -> warning 12 screen
        Item {
            Image {
                id: image118
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle152
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element93
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image119
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error12.png"
                }

                Rectangle {
                    id: rectangle153
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element94
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 36 -> warning 13 screen
        Item {
            Image {
                id: image120
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle154
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element95
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image121
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error13.png"
                }

                Rectangle {
                    id: rectangle155
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element96
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 37 -> warning 14 screen
        Item {
            Image {
                id: image122
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle156
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element97
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image123
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error14.png"
                }

                Rectangle {
                    id: rectangle157
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element99
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 38 -> warning 15 screen
        Item {
            Image {
                id: image124
                fillMode: Image.PreserveAspectFit
                Rectangle {
                    id: rectangle158
                    x: 53
                    y: 44
                    width: 1167
                    height: 91
                    color: "#008aa2"
                    radius: 8
                    Text {
                        id: element100
                        color: "#ffffff"
                        text: qsTr("Warning")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 50
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }

                Image {
                    id: image125
                    x: 127
                    y: 238
                    width: 977
                    height: 266
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/error15.png"
                }

                Rectangle {
                    id: rectangle159
                    x: 465
                    y: 697
                    width: 282
                    height: 65
                    color: "#d9d9d9"
                    radius: 8
                    Text {
                        id: element101
                        color: "#004689"
                        text: qsTr("OK")
                        verticalAlignment: Text.AlignVCenter
                        font.pixelSize: 30
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        font.family: "Arial"
                        anchors.fill: parent
                    }
                }
                source: "IMGSQML/BG.png"
                anchors.fill: parent
            }
        }
        //index 39 -> dispence report screen
        Item {
            Image {
                id: image126
                anchors.fill: parent
                fillMode: Image.PreserveAspectFit
                source: "IMGSQML/BG.png"

                Textkeybord {
                    id: textkeybord2
                    x: 26
                    y: 368
                    Button {
                        id: buttonone
                        x: 7
                        y: 2
                        text: qsTr("1")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103.text.length<200)
                            {
                                element103.text += button.text;
                            }
                        }

                    }

                    Button {
                        id: button2one
                        x: 877
                        y: 60
                        text: qsTr("I")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button2.text;
                            }
                        }
                    }

                    Button {
                        id: button3one
                        x: 755
                        y: 60
                        text: qsTr("U")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                name.text += button3.text;
                            }
                        }
                    }

                    Button {
                        id: button4one
                        x: 639
                        y: 60
                        text: qsTr("Y")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button4.text;
                            }
                        }
                    }

                    Button {
                        id: button5one
                        x: 511
                        y: 60
                        text: qsTr("T")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button5.text;
                            }
                        }
                    }

                    Button {
                        id: button6one
                        x: 384
                        y: 60
                        text: qsTr("R")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button6.text;
                            }
                        }
                    }

                    Button {
                        id: button7one
                        x: 251
                        y: 60
                        text: qsTr("E")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button7.text;
                            }}
                    }

                    Button {
                        id: button8one
                        x: 137
                        y: 60
                        text: qsTr("W")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button8.text;
                            }}
                    }

                    Button {
                        id: button9one
                        x: 20
                        y: 60
                        text: qsTr("Q")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button9.text;
                            }}
                    }

                    Button {
                        id: button10one
                        x: 992
                        y: -1
                        text: qsTr("9")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button10.text;
                            }}
                    }

                    Button {
                        id: button11one
                        x: 877
                        y: 0
                        text: qsTr("8")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button11.text;
                            }}
                    }

                    Button {
                        id: button12one
                        x: 1128
                        y: 0
                        text: qsTr("0")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button12.text;
                            }}
                    }

                    Button {
                        id: button13one
                        x: 755
                        y: -1
                        text: qsTr("7")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button13.text;
                            }}
                    }

                    Button {
                        id: button14one
                        x: 634
                        y: 5
                        text: qsTr("6")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button14.text;
                            }}
                    }

                    Button {
                        id: button15one
                        x: 511
                        y: 5
                        text: qsTr("5")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button15.text;
                            }}
                    }

                    Button {
                        id: button16one
                        x: 384
                        y: 3
                        text: qsTr("4")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button16.text;
                            }}
                    }

                    Button {
                        id: button17one
                        x: 257
                        y: 0
                        text: qsTr("3")
                        z: 1
                        opacity: 0
                        onClicked: {if(element103 .text.length<200)
                            {
                                element103 .text += button17.text;
                            }}
                    }

                    Button {
                        id: button18one
                        x: 137
                        y: 3
                        text: qsTr("2")
                        z: 1
                        opacity: 0
                        onClicked: {if(element103 .text.length<200)
                            {
                                element103 .text += button18.text;
                            }}
                    }

                    Button {
                        id: button19one
                        x: 1005
                        y: 60
                        text: qsTr("O")
                        z: 1
                        opacity: 0
                        onClicked: {if(element103 .text.length<200)
                            {
                                element103 .text += button19one.text;
                            }}
                    }

                    Button {
                        id: button20one
                        x: 1128
                        y: 51
                        text: qsTr("P")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button20one.text;
                            }}
                    }

                    Button {
                        id: button21one
                        x: 864
                        y: 163
                        text: qsTr("M")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button21one.text;
                            }}
                    }

                    Button {
                        id: button22one
                        x: 742
                        y: 163
                        text: qsTr("N")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                name.text += button22one.text;
                            }}
                    }

                    Button {
                        id: button23one
                        x: 626
                        y: 163
                        text: qsTr("B")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button23one.text;
                            }}
                    }

                    Button {
                        id: button24one
                        x: 498
                        y: 163
                        text: qsTr("V")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button24one.text;
                            }
                        }
                    }

                    Button {
                        id: button25one
                        x: 371
                        y: 163
                        text: qsTr("C")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button25one.text;
                            }}
                    }

                    Button {
                        id: button26one
                        x: 257
                        y: 163
                        text: qsTr("X")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button26one.text;
                            }}
                    }

                    Button {
                        id: button27one
                        x: 124
                        y: 163
                        text: qsTr("Z")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button27one.text;
                            }}
                    }

                    Button {
                        id: button28one
                        x: 7
                        y: 163
                        text: qsTr("_")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button28one.text;
                            }}
                    }



                    Button {
                        id: backspaceone
                        x: 1128
                        y: 163
                        z: 1
                        opacity: 0
                        onClicked: {
                            element103 .text = element103 .text.substring(0, element103 .text.length - 1)
                        }

                    }

                    Button {
                        id: button31one
                        x: 947
                        y: 106
                        text: qsTr("K")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button31.text;
                            }}
                    }

                    Button {
                        id: button32one
                        x: 825
                        y: 106
                        text: qsTr("J")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button32.text;
                            }}
                    }

                    Button {
                        id: button33one
                        x: 709
                        y: 106
                        text: qsTr("H")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button33.text;
                            }}
                    }

                    Button {
                        id: button34one
                        x: 581
                        y: 106
                        text: qsTr("G")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button34.text;
                            }}
                    }

                    Button {
                        id: button35one
                        x: 454
                        y: 106
                        text: qsTr("F")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button35.text;
                            }}
                    }

                    Button {
                        id: button36one
                        x: 340
                        y: 106
                        text: qsTr("D")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button36.text;
                            }}
                    }

                    Button {
                        id: button37one
                        x: 207
                        y: 106
                        text: qsTr("S")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button37.text;
                            }}
                    }

                    Button {
                        id: button38one
                        x: 90
                        y: 106
                        text: qsTr("A")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button38.text;
                            }}
                    }

                    Button {
                        id: button39one
                        x: 1075
                        y: 106
                        text: qsTr("L")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += button39.text;
                            }}
                    }

                    Button {
                        id: dotone
                        x: 147
                        y: 221
                        text: qsTr(".")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += dot.text;
                            }
                        }
                    }

                    Button {
                        id: spaceone
                        x: 257
                        y: 221
                        width: 848
                        height: 40
                        text: qsTr(" ")
                        z: 1
                        opacity: 0
                        onClicked: {
                            if(element103 .text.length<200)
                            {
                                element103 .text += space.text;
                            }}
                    }
                }

                Timedisplay {
                    id: timedisplay22
                    x: 1138
                    y: 726
                }

                Datedisplay {
                    id: datedisplay22
                    x: 137
                    y: 723
                    width: 130
                    height: 43
                }
            }

            Rectangle {
                id: rectangle160
                x: 43
                y: 23
                width: 1195
                height: 83
                color: "#008aa2"
                radius: 8
                Text {
                    id: element102
                    color: "#f5f5f5"
                    text: qsTr("Dispense Report")
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 50
                    font.bold: true
                    font.family: "Arial"
                }
            }

            Rectangle {
                id: rectangle161
                x: 43
                y: 112
                width: 237
                height: 88
                color: "#004689"
                radius: 8
                Image {
                    id: image127
                    anchors.fill: parent
                    anchors.topMargin: 0
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/User Namelabel.png"
                    anchors.rightMargin: 8
                    anchors.bottomMargin: 0
                    anchors.leftMargin: 19
                }
            }

            Rectangle {
                id: rectangle162
                x: 286
                y: 114
                width: 952
                height: 86
                color: "#d9d9d9"
                radius: 8
                border.color: "#ffffff"
                Text {
                    id: usernamebox1
                    color: "#004689"
                    text: qsTr("")
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignLeft
                    font.pixelSize: 50
                    font.bold: true
                    font.family: "Arial"
                }
            }

            Rectangle {
                id: rectangle163
                x: 44
                y: 206
                width: 237
                height: 137
                color: "#004689"
                radius: 8
                Image {
                    id: image128
                    anchors.fill: parent
                    anchors.topMargin: 0
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/Dispense Comments.png"
                    anchors.rightMargin: 17
                    anchors.bottomMargin: 0
                    anchors.leftMargin: 17
                }
            }

            Rectangle {
                id: rectangle164
                x: 287
                y: 209
                width: 716
                height: 134
                color: "#d9d9d9"
                radius: 8
                border.color: "#ffffff"
                Text {
                    id: element1032
                    color: "#004689"
                    textFormat: Text.RichText
                    anchors.fill: parent
                    verticalAlignment: Text.AlignTop
                    horizontalAlignment: Text.AlignLeft
                    font.pixelSize: 30
                    z: 2
                    font.bold: true
                    font.family: "Arial"

                    TextEdit {
                        id: element103
                        text: qsTr("")
                        font.family: "Arial"
                        anchors.fill: parent
                        font.pixelSize: 14
                        wrapMode: TextEdit.WordWrap
                    }
                }
            }

            Rectangle {
                id: rectangle165
                x: 1045
                y: 725
                width: 87
                height: 43
                color: "#004689"
                radius: 8
                Text {
                    id: element213
                    color: "#f5f5f5"
                    text: qsTr("Time")
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    font.bold: true
                    font.family: "Arial"
                }
            }

            Rectangle {
                id: rectangle166
                x: 44
                y: 722
                width: 87
                height: 43
                color: "#004689"
                radius: 8
                Text {
                    id: element214
                    color: "#f5f5f5"
                    text: qsTr("Date")
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 30
                    horizontalAlignment: Text.AlignHCenter
                    font.bold: true
                    font.family: "Arial"
                }
            }

            Rectangle {
                id: rectangle167
                x: 1009
                y: 209
                width: 230
                height: 137
                color: "#d9d9d9"
                radius: 8
                border.color: "#ffffff"
                Image {
                    id: image129
                    anchors.fill: parent
                    fillMode: Image.PreserveAspectFit
                    source: "IMGSQML/printimg1.png"
                    MouseArea {
                        id: despenseprint1
                        anchors.fill: parent
                        onClicked: {
                            element103 .text=""
                            numkeypad.visible=false
                            backkeypad.visible=false
                            stackLayout.currentIndex=0;
                            image24.source="IMGSQML/despensebut.png"
                            image24.i=0
                        }
                    }
                }
            }
        }
    }
}







































































































































/*##^## Designer {
    D{i:1;invisible:true}D{i:90;invisible:true}D{i:92;anchors_height:100;anchors_width:100;anchors_x:293;anchors_y:30}
D{i:91;anchors_x:19;anchors_y:28}D{i:108;invisible:true}D{i:111;invisible:true}D{i:120;invisible:true}
D{i:128;anchors_height:100;anchors_width:100;anchors_x:121;anchors_y:16}D{i:110;invisible:true}
D{i:109;invisible:true}D{i:254;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}
D{i:255;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}D{i:256;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}
D{i:257;anchors_height:100;anchors_width:100;anchors_x:37;anchors_y:15}D{i:258;anchors_height:100;anchors_width:100;anchors_x:37;anchors_y:15}
D{i:259;anchors_x:36;anchors_y:18}D{i:260;anchors_height:100;anchors_width:100;anchors_x:36;anchors_y:18}
D{i:261;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:262;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:263;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:264;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:265;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}D{i:266;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}
D{i:267;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}D{i:270;anchors_height:100;anchors_width:100;anchors_x:36;anchors_y:18}
D{i:271;anchors_height:100;anchors_width:100;anchors_x:36;anchors_y:18}D{i:273;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:274;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:275;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:276;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:278;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:277;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:279;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}
D{i:280;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}D{i:281;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}
D{i:282;anchors_height:100;anchors_width:100;anchors_x:37;anchors_y:15}D{i:283;anchors_height:100;anchors_width:100;anchors_x:37;anchors_y:15}
D{i:284;anchors_height:100;anchors_width:100;anchors_x:36;anchors_y:18}D{i:285;anchors_height:100;anchors_width:100;anchors_x:36;anchors_y:18}
D{i:286;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:272;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:288;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:287;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:290;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:289;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:269;anchors_height:100;anchors_width:100;anchors_x:37;anchors_y:15}D{i:268;anchors_height:100;anchors_width:100;anchors_x:37;anchors_y:15}
D{i:294;anchors_height:100;anchors_width:100;anchors_x:37;anchors_y:15}D{i:293;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}
D{i:296;anchors_x:36;anchors_y:18}D{i:295;anchors_x:37;anchors_y:15}D{i:298;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:297;anchors_height:100;anchors_width:100;anchors_x:36;anchors_y:18}D{i:300;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}
D{i:299;anchors_height:100;anchors_width:100;anchors_x:558;anchors_y:37}D{i:331;anchors_height:100;anchors_width:100;anchors_x:229;anchors_y:31}
D{i:330;anchors_height:100;anchors_width:100;anchors_x:229;anchors_y:31}D{i:333;anchors_height:100;anchors_width:100;anchors_x:229;anchors_y:31}
D{i:332;anchors_height:100;anchors_width:100;anchors_x:229;anchors_y:31}D{i:292;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}
D{i:291;anchors_height:100;anchors_width:100;anchors_x:307;anchors_y:27}D{i:338;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:340;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:339;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:342;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:341;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:344;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:343;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:348;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:349;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:350;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:351;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:352;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:353;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:347;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:354;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:355;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:357;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:356;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:359;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:358;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:346;anchors_height:100;anchors_width:100;anchors_x:229;anchors_y:31}
D{i:345;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:363;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:362;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:365;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:364;anchors_height:100;anchors_width:100;anchors_x:459;anchors_y:315}D{i:367;anchors_height:100;anchors_width:100;anchors_x:207;anchors_y:46}
D{i:366;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:369;anchors_height:100;anchors_width:100;anchors_x:241;anchors_y:44}
D{i:368;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:371;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:370;anchors_height:100;anchors_width:100;anchors_x:241;anchors_y:44}D{i:373;anchors_height:100;anchors_width:100;anchors_x:312;anchors_y:33}
D{i:372;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:375;anchors_height:100;anchors_width:100;anchors_x:466;anchors_y:326}
D{i:374;anchors_height:100;anchors_width:100;anchors_x:312;anchors_y:33}D{i:376;anchors_height:100;anchors_width:100;anchors_x:226;anchors_y:55}
D{i:378;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:377;anchors_height:92;anchors_width:195;anchors_x:226;anchors_y:55}
D{i:380;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}D{i:379;anchors_height:100;anchors_width:100;anchors_x:459;anchors_y:315}
D{i:382;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}D{i:381;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
D{i:384;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}D{i:383;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}
D{i:386;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:385;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}
D{i:387;anchors_height:100;anchors_width:100;anchors_x:207;anchors_y:46}D{i:389;anchors_height:100;anchors_width:100;anchors_x:241;anchors_y:44}
D{i:388;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}D{i:391;anchors_height:100;anchors_width:100;anchors_x:226;anchors_y:55}
D{i:390;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}D{i:393;anchors_height:100;anchors_width:100;anchors_x:312;anchors_y:33}
D{i:392;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}D{i:395;anchors_height:100;anchors_width:100;anchors_x:466;anchors_y:326}
D{i:394;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:397;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}
D{i:396;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}D{i:399;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
D{i:398;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}D{i:401;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}
D{i:400;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}D{i:403;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}
D{i:402;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:406;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}
D{i:405;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:404;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
D{i:409;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}D{i:408;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
D{i:407;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}D{i:410;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}
D{i:412;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}D{i:411;anchors_height:775;anchors_width:1246;anchors_x:396;anchors_y:133}
D{i:414;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:413;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}
D{i:361;anchors_height:92;anchors_width:195;anchors_x:226;anchors_y:55}D{i:360;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:417;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:418;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}
D{i:421;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:420;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}
D{i:419;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:425;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:424;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:427;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:426;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:429;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:428;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}D{i:431;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:430;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}D{i:423;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:422;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:433;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:432;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}D{i:435;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:434;anchors_height:775;anchors_width:1246;anchors_x:396;anchors_y:133}D{i:437;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:436;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:439;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:438;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:441;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:440;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:443;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:442;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:445;anchors_height:100;anchors_width:100;anchors_x:530;anchors_y:299}
D{i:444;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:447;anchors_height:100;anchors_width:100;anchors_x:463;anchors_y:362}
D{i:446;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:449;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:448;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:451;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:450;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:453;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:452;anchors_height:100;anchors_width:100;anchors_x:158;anchors_y:30}D{i:455;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:454;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:456;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:458;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:457;anchors_height:100;anchors_width:100;anchors_x:530;anchors_y:299}
D{i:460;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:459;anchors_height:100;anchors_width:100;anchors_x:463;anchors_y:362}
D{i:462;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:463;anchors_height:100;anchors_width:100;anchors_x:158;anchors_y:30}
D{i:464;anchors_height:100;anchors_width:100;anchors_x:158;anchors_y:30}D{i:465;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:466;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:467;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:468;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:469;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:470;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:471;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:472;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:473;anchors_height:100;anchors_width:100;anchors_x:182;anchors_y:100}
D{i:461;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:416;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
D{i:415;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:478;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:477;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:480;anchors_height:100;anchors_width:100;anchors_x:182;anchors_y:100}
D{i:479;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:476;anchors_height:100;anchors_width:100;anchors_x:182;anchors_y:100}
D{i:481;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:482;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:484;anchors_height:100;anchors_width:100;anchors_x:415;anchors_y:315}D{i:483;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:486;anchors_height:100;anchors_width:100;anchors_x:182;anchors_y:42}D{i:485;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}
D{i:488;anchors_height:100;anchors_width:100;anchors_x:415;anchors_y:315}D{i:487;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:490;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:491;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:492;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:493;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:494;anchors_height:100;anchors_width:100;anchors_x:158;anchors_y:30}D{i:495;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:496;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:497;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:498;anchors_height:100;anchors_width:100;anchors_x:105;anchors_y:47}D{i:499;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:500;anchors_height:100;anchors_width:100;anchors_x:415;anchors_y:315}D{i:501;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:489;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:475;anchors_height:100;anchors_width:100;anchors_x:182;anchors_y:100}
D{i:474;anchors_height:100;anchors_width:100;anchors_x:463;anchors_y:362}D{i:506;anchors_height:100;anchors_width:100;anchors_x:182;anchors_y:100}
D{i:505;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:508;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:507;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:510;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:509;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:512;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:511;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:514;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:513;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:516;anchors_height:100;anchors_width:100;anchors_x:415;anchors_y:315}
D{i:515;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:518;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:517;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:520;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:519;anchors_height:100;anchors_width:100;anchors_x:399;anchors_y:256}D{i:522;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:521;anchors_height:100;anchors_width:100;anchors_x:88;anchors_y:40}D{i:524;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:523;anchors_height:100;anchors_width:100;anchors_x:399;anchors_y:256}D{i:526;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:525;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}D{i:528;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:527;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}D{i:530;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:529;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}D{i:532;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:531;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}D{i:534;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:533;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}D{i:535;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}
D{i:504;anchors_height:100;anchors_width:100;anchors_x:415;anchors_y:315}D{i:536;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}
D{i:537;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}D{i:539;anchors_height:100;anchors_width:100;anchors_x:196;anchors_y:27}
D{i:538;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:541;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:540;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:543;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:544;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}D{i:545;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:546;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}D{i:547;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:548;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}D{i:549;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:550;anchors_height:100;anchors_width:100;anchors_x:128;anchors_y:45}D{i:551;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:552;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}D{i:553;anchors_height:100;anchors_width:100;anchors_x:142;anchors_y:66}
D{i:554;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:542;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:503;anchors_height:100;anchors_width:100;anchors_x:113;anchors_y:18}D{i:502;anchors_height:100;anchors_width:100;anchors_x:182;anchors_y:42}
D{i:557;anchors_height:100;anchors_width:100;anchors_x:142;anchors_y:66}D{i:558;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:560;anchors_height:100;anchors_width:100;anchors_x:193;anchors_y:34}D{i:559;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:562;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:561;anchors_height:100;anchors_width:100;anchors_x:142;anchors_y:66}
D{i:564;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:563;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:566;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:565;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:568;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:567;anchors_height:100;anchors_width:100;anchors_x:374;anchors_y:36}
D{i:570;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:569;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:572;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:571;anchors_height:100;anchors_width:100;anchors_x:577;anchors_y:291}
D{i:574;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:573;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}
D{i:576;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:575;anchors_height:100;anchors_width:100;anchors_x:374;anchors_y:36}
D{i:578;anchors_height:100;anchors_width:100;anchors_x:128;anchors_y:45}D{i:577;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:580;anchors_height:100;anchors_width:100;anchors_x:68;anchors_y:43}D{i:579;anchors_height:100;anchors_width:100;anchors_x:577;anchors_y:291}
D{i:582;anchors_height:100;anchors_width:100;anchors_x:360;anchors_y:239}D{i:581;anchors_height:100;anchors_width:100;anchors_x:142;anchors_y:66}
D{i:584;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:583;anchors_height:100;anchors_width:100;anchors_x:577;anchors_y:291}
D{i:586;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:585;anchors_height:100;anchors_width:100;anchors_x:111;anchors_y:30}
D{i:588;anchors_height:100;anchors_width:100;anchors_x:193;anchors_y:34}D{i:587;anchors_height:100;anchors_width:100;anchors_x:137;anchors_y:33}
D{i:589;anchors_height:100;anchors_width:100;anchors_x:141;anchors_y:38}D{i:591;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:590;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:556;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:592;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:594;anchors_height:100;anchors_width:100;anchors_x:360;anchors_y:239}
D{i:593;anchors_height:100;anchors_width:100;anchors_x:77;anchors_y:37}D{i:555;anchors_height:100;anchors_width:100;anchors_x:210;anchors_y:129}
D{i:597;anchors_height:100;anchors_width:100;anchors_x:97;anchors_y:42}D{i:598;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:601;anchors_height:100;anchors_width:100;anchors_x:77;anchors_y:37}D{i:600;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:603;anchors_height:100;anchors_width:100;anchors_x:131;anchors_y:26}D{i:602;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:605;anchors_height:100;anchors_width:100;anchors_x:157;anchors_y:46}D{i:604;anchors_height:100;anchors_width:100;anchors_x:193;anchors_y:34}
D{i:607;anchors_height:100;anchors_width:100;anchors_x:202;anchors_y:43}D{i:606;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:609;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}D{i:608;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:599;anchors_height:100;anchors_width:100;anchors_x:137;anchors_y:33}D{i:612;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:611;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:614;anchors_height:100;anchors_width:100;anchors_x:360;anchors_y:239}
D{i:613;anchors_height:100;anchors_width:100;anchors_x:97;anchors_y:42}D{i:616;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:615;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:618;anchors_height:100;anchors_width:100;anchors_x:577;anchors_y:291}
D{i:617;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:620;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:619;anchors_height:100;anchors_width:100;anchors_x:202;anchors_y:43}D{i:610;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}
D{i:622;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:621;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}
D{i:624;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}D{i:623;anchors_height:100;anchors_width:100;anchors_x:202;anchors_y:43}
D{i:626;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}D{i:625;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}
D{i:596;anchors_height:100;anchors_width:100;anchors_x:142;anchors_y:66}D{i:595;anchors_height:100;anchors_width:100;anchors_x:92;anchors_y:47}
D{i:630;anchors_height:100;anchors_width:100;anchors_x:360;anchors_y:239}D{i:631;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:629;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:633;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}
D{i:634;anchors_height:100;anchors_width:100;anchors_x:137;anchors_y:33}D{i:635;anchors_height:100;anchors_width:100;anchors_x:131;anchors_y:26}
D{i:632;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:636;anchors_height:100;anchors_width:100;anchors_x:131;anchors_y:26}
D{i:637;anchors_height:100;anchors_width:100;anchors_x:157;anchors_y:46}D{i:639;anchors_height:100;anchors_width:100;anchors_x:202;anchors_y:43}
D{i:638;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:641;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}
D{i:640;anchors_height:100;anchors_width:100;anchors_x:77;anchors_y:37}D{i:643;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:642;anchors_height:100;anchors_width:100;anchors_x:92;anchors_y:47}D{i:628;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:627;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:648;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:647;anchors_height:100;anchors_width:100;anchors_x:92;anchors_y:47}D{i:650;anchors_height:100;anchors_width:100;anchors_x:97;anchors_y:42}
D{i:649;anchors_height:100;anchors_width:100;anchors_x:97;anchors_y:42}D{i:652;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}
D{i:651;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:654;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}
D{i:653;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:656;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:655;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:658;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:657;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:660;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:659;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:662;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:661;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:664;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:663;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:666;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:665;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:667;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:668;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:669;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:670;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:671;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:672;anchors_height:100;anchors_width:100;anchors_x:131;anchors_y:26}D{i:673;anchors_height:100;anchors_width:100;anchors_x:131;anchors_y:26}
D{i:674;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:675;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:676;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:678;anchors_height:100;anchors_width:100;anchors_x:157;anchors_y:46}
D{i:677;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:646;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:679;anchors_height:100;anchors_width:100;anchors_x:157;anchors_y:46}D{i:680;anchors_height:100;anchors_width:100;anchors_x:202;anchors_y:43}
D{i:682;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}D{i:681;anchors_height:100;anchors_width:100;anchors_x:202;anchors_y:43}
D{i:684;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:683;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}
D{i:686;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:687;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:688;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:689;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:690;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:691;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}
D{i:692;anchors_height:100;anchors_width:100;anchors_x:590;anchors_y:350}D{i:693;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:694;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:695;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:696;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:697;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:685;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:645;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:644;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:702;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}
D{i:701;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:700;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:705;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}D{i:704;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}
D{i:707;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}D{i:706;anchors_height:100;anchors_width:100;anchors_x:133;anchors_y:16}
D{i:709;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:708;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:711;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:710;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:713;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}D{i:712;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:715;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:714;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:703;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:716;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:717;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:719;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}
D{i:718;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:721;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:720;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:723;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:722;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:725;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:724;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:727;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:726;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:729;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:728;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:731;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:730;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}D{i:733;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:734;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:735;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:736;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:737;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:738;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:739;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:740;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:741;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:742;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:743;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:744;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:732;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}
D{i:699;anchors_height:100;anchors_width:100;anchors_x:131;anchors_y:26}D{i:698;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:749;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}D{i:748;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}
D{i:751;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:750;anchors_height:100;anchors_width:100;anchors_x:96;anchors_y:37}
D{i:753;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:752;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:755;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:754;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:757;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:756;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:759;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:758;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:761;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:760;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:763;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:762;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:765;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:764;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:767;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:766;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:769;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:768;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:747;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:770;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:771;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:773;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:772;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:775;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:774;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:777;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:778;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:779;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:780;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:781;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:782;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:783;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:784;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:785;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:786;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:787;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:788;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:776;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:746;anchors_height:100;anchors_width:100;anchors_x:82;anchors_y:44}D{i:745;anchors_height:100;anchors_width:100;anchors_x:597;anchors_y:350}
D{i:797;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:796;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:799;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:798;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:801;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:800;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:791;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:802;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:803;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:805;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:804;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:812;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:813;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:814;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:815;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:816;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:817;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:790;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}
D{i:789;anchors_height:100;anchors_width:100;anchors_x:132;anchors_y:26}D{i:965;anchors_x:535;anchors_y:46}
D{i:968;anchors_x:130;anchors_y:26}D{i:963;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:972;anchors_x:535;anchors_y:46}D{i:975;anchors_x:130;anchors_y:26}D{i:970;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:979;anchors_x:535;anchors_y:46}D{i:982;anchors_x:130;anchors_y:26}D{i:977;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:986;anchors_x:535;anchors_y:46}D{i:989;anchors_x:130;anchors_y:26}D{i:984;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:993;anchors_x:535;anchors_y:46}D{i:996;anchors_x:130;anchors_y:26}D{i:991;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1000;anchors_x:535;anchors_y:46}D{i:1003;anchors_x:130;anchors_y:26}D{i:998;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1007;anchors_x:535;anchors_y:46}D{i:1010;anchors_x:130;anchors_y:26}D{i:1005;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1014;anchors_x:535;anchors_y:46}D{i:1017;anchors_x:130;anchors_y:26}D{i:1012;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1021;anchors_x:535;anchors_y:46}D{i:1024;anchors_x:130;anchors_y:26}D{i:1019;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1028;anchors_x:535;anchors_y:46}D{i:1031;anchors_x:130;anchors_y:26}D{i:1026;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1035;anchors_x:535;anchors_y:46}D{i:1038;anchors_x:130;anchors_y:26}D{i:1033;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1042;anchors_x:535;anchors_y:46}D{i:1045;anchors_x:130;anchors_y:26}D{i:1040;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1049;anchors_x:535;anchors_y:46}D{i:1052;anchors_x:130;anchors_y:26}D{i:1047;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1056;anchors_x:535;anchors_y:46}D{i:1059;anchors_x:130;anchors_y:26}D{i:1054;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1063;anchors_x:535;anchors_y:46}D{i:1066;anchors_x:130;anchors_y:26}D{i:1061;anchors_height:100;anchors_width:100;anchors_x:544;anchors_y:380}
D{i:1069;anchors_height:100;anchors_width:100;anchors_x:442;anchors_y:202}D{i:1114;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}
D{i:1113;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:1116;anchors_height:100;anchors_width:100;anchors_x:466;anchors_y:326}
D{i:1115;anchors_height:100;anchors_width:100;anchors_x:312;anchors_y:33}D{i:1118;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}
D{i:1117;anchors_height:92;anchors_width:195;anchors_x:226;anchors_y:55}D{i:1120;anchors_height:100;anchors_width:100;anchors_x:207;anchors_y:46}
D{i:1119;anchors_height:92;anchors_width:195;anchors_x:61;anchors_y:3}D{i:1123;anchors_height:20;anchors_width:80;anchors_x:8;anchors_y:8}
D{i:1122;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:1121;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
D{i:1125;anchors_height:100;anchors_width:100;anchors_x:100;anchors_y:16}D{i:1124;anchors_height:775;anchors_width:1246;anchors_x:396;anchors_y:133}
D{i:1127;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}D{i:1126;anchors_height:100;anchors_width:100;anchors_x:199;anchors_y:29}
D{i:1130;anchors_height:100;anchors_width:100;anchors_x:176;anchors_y:22}D{i:1129;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
D{i:1128;anchors_height:100;anchors_width:100;anchors_x:127;anchors_y:27}
}
 ##^##*/
