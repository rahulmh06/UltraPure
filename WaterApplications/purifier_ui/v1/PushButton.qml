import QtQuick 2.0
import QtGraphicalEffects 1.0
import QtQuick.Controls 2.5

Button {

            id: root
            property color backgroundDefaultColor: "#d9d9d9"
            property color backgroundPressedColor: Qt.darker(backgroundDefaultColor, 1.0)
            property color contentItemTextColor: "white"
            width: 100
            height: 60
            checked: false
            autoExclusive: true


            checkable: true

            background: Rectangle {
                implicitWidth: 60
                implicitHeight: 37
                color: root.down ? root.backgroundPressedColor : root.backgroundDefaultColor
                radius: 0
                layer.enabled: true
                layer.effect: DropShadow {
                    transparentBorder: true
                    color: root.down ? root.backgroundPressedColor : root.backgroundDefaultColor
                    samples: 20
                }
            }

            Image {
                id: image20
                x: 4
                y: 10
                width: 61
                height: 44
                fillMode: Image.PreserveAspectFit
                source: "MegaOhmSymbolNoBG.png"
            }

            Connections {
                target: root
                onClicked: { root.state = "MicroSiemens" }
            }

            Connections {
                target: button
                onClicked: { root.state = "MegaOhm" }
            }

            Button {
                id: button
                x: 50
                y: 0
                width: 44
                height: 60
                text: qsTr("")
                opacity: 0
                autoExclusive: true
                checkable: true
                autoRepeat: true
            }
            states: [
                State {
                    name: "MicroSiemens"

                    PropertyChanges {
                        target: image20
                        source: "MicrosiemensNoBG.png"
                    }

                    PropertyChanges {
                        target: root
                        autoRepeat: true
                    }
                },
                State {
                    name: "MegaOhm"

                    PropertyChanges {
                        target: image20
                        source: "MegaOhmSymbolNoBG.png"
                    }

                    PropertyChanges {
                        target: root
                        autoRepeat: true
                    }
                }
            ]
}


























































































/*##^## Designer {
    D{i:0;height:60;width:68}
}
 ##^##*/
