import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root

    property string title: "Telemetry Log"
    property int maxRows: 120
    property var model: null

    width: 540
    height: 220

    ColumnLayout {
        anchors.fill: parent
        spacing: 8

        Label {
            text: root.title
            font.bold: true
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#0b1220"
            radius: 6
            border.color: Qt.rgba(1, 1, 1, 0.08)

            ListView {
                id: lv
                anchors.fill: parent
                anchors.margins: 8
                clip: true
                model: root.model

                delegate: Rectangle {
                    width: lv.width
                    height: 24
                    color: index % 2 ? Qt.rgba(1, 1, 1, 0.03) : Qt.rgba(1, 1, 1, 0.0)

                    Row {
                        anchors.fill: parent
                        spacing: 10

                        // Keep it readable; show key fields only
                        Text { text: us < 0 ? "-" : us + "cm"; width: 70; color: "#7cfc9a"; font.pixelSize: 12 }
                        Text { text: "L:" + lineLD; width: 48; color: "#00e5ff"; font.pixelSize: 12 }
                        Text { text: "R:" + lineRD; width: 48; color: "#00e5ff"; font.pixelSize: 12 }
                        Text { text: "Light:" + lightD; width: 70; color: "#ffd54f"; font.pixelSize: 12 }
                        Text { text: "IR:" + ir; width: 40; color: ir ? "#ffd54f" : "#90A4AE"; font.pixelSize: 12 }
                        Text { text: "M:" + motorL + "/" + motorR; width: 150; color: "#cfd8dc"; font.pixelSize: 12 }
                        Text { text: "T:" + tempC; width: 70; color: "#c5cae9"; font.pixelSize: 12 }
                    }
                }
            }
        }
    }
}

