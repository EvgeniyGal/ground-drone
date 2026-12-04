import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Controls.Material

ApplicationWindow {
    id: root
    width: 1100
    height: 720
    visible: true
    title: qsTr("Ground Drone — Desktop Tester")
    Material.theme: Material.Dark
    Material.accent: Material.Teal
    Material.primary: Material.BlueGrey

    property int driveLeft: 0
    property int driveRight: 0
    property bool driveDirty: false

    function sendDrive() {
        driveDirty = true
    }

    Timer {
        interval: 50
        running: true
        repeat: true
        onTriggered: {
            if (driveDirty && drone.connected) {
                driveDirty = false
                drone.setMotors(driveLeft, driveRight)
            }
        }
    }

    header: ToolBar {
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 12
            anchors.rightMargin: 12
            spacing: 10

            Label {
                text: qsTr("Serial")
                font.bold: true
            }

            ComboBox {
                id: portBox
                Layout.preferredWidth: 140
                model: serialLink.ports
            }

            Button {
                text: qsTr("Refresh")
                onClicked: serialLink.refreshPorts()
            }

            Button {
                text: serialLink.open ? qsTr("Disconnect") : qsTr("Connect")
                highlighted: !serialLink.open
                onClicked: {
                    if (serialLink.open)
                        serialLink.disconnectPort()
                    else
                        serialLink.connectPort(portBox.currentText, 115200)
                }
            }

            Label {
                text: drone.statusText
                color: drone.connected ? "#7CFC9A" : "#FF8A80"
                Layout.fillWidth: true
            }

            Button {
                text: qsTr("PING")
                enabled: drone.connected
                onClicked: drone.ping()
            }

            Button {
                text: qsTr("STOP")
                enabled: drone.connected
                Material.background: Material.Red
                onClicked: {
                    driveLeft = 0
                    driveRight = 0
                    leftSlider.value = 0
                    rightSlider.value = 0
                    drone.stop()
                }
            }
        }
    }

    ScrollView {
        anchors.fill: parent
        contentWidth: availableWidth
        clip: true

        Pane {
            width: root.width
            padding: 16
            background: null

            ColumnLayout {
                width: parent.availableWidth
                spacing: 16

            // Drive
            GroupBox {
                title: qsTr("Motors (DRV8833)")
                Layout.fillWidth: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: qsTr("Left"); Layout.preferredWidth: 60 }
                        Slider {
                            id: leftSlider
                            from: -255; to: 255; stepSize: 1; value: 0
                            Layout.fillWidth: true
                            onMoved: {
                                driveLeft = Math.round(value)
                                sendDrive()
                            }
                            onPressedChanged: if (!pressed && Math.abs(value) < 8) {
                                value = 0; driveLeft = 0; sendDrive()
                            }
                        }
                        Label {
                            text: Math.round(leftSlider.value)
                            Layout.preferredWidth: 40
                            horizontalAlignment: Text.AlignRight
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: qsTr("Right"); Layout.preferredWidth: 60 }
                        Slider {
                            id: rightSlider
                            from: -255; to: 255; stepSize: 1; value: 0
                            Layout.fillWidth: true
                            onMoved: {
                                driveRight = Math.round(value)
                                sendDrive()
                            }
                            onPressedChanged: if (!pressed && Math.abs(value) < 8) {
                                value = 0; driveRight = 0; sendDrive()
                            }
                        }
                        Label {
                            text: Math.round(rightSlider.value)
                            Layout.preferredWidth: 40
                            horizontalAlignment: Text.AlignRight
                        }
                    }

                    RowLayout {
                        Button {
                            text: qsTr("Forward")
                            onClicked: {
                                leftSlider.value = 180; rightSlider.value = 180
                                driveLeft = 180; driveRight = 180; sendDrive()
                            }
                        }
                        Button {
                            text: qsTr("Back")
                            onClicked: {
                                leftSlider.value = -180; rightSlider.value = -180
                                driveLeft = -180; driveRight = -180; sendDrive()
                            }
                        }
                        Button {
                            text: qsTr("Turn L")
                            onClicked: {
                                leftSlider.value = -160; rightSlider.value = 160
                                driveLeft = -160; driveRight = 160; sendDrive()
                            }
                        }
                        Button {
                            text: qsTr("Turn R")
                            onClicked: {
                                leftSlider.value = 160; rightSlider.value = -160
                                driveLeft = 160; driveRight = -160; sendDrive()
                            }
                        }
                        Label {
                            text: qsTr("Feedback L/R: %1 / %2").arg(drone.motorL).arg(drone.motorR)
                            Layout.fillWidth: true
                            horizontalAlignment: Text.AlignRight
                        }
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 16

                GroupBox {
                    title: qsTr("Servo MG90S")
                    Layout.fillWidth: true
                    ColumnLayout {
                        anchors.fill: parent
                        Slider {
                            id: servoSlider
                            from: 0; to: 180; value: 90
                            Layout.fillWidth: true
                            onMoved: drone.setServo(Math.round(value))
                        }
                        Label { text: qsTr("Angle: %1° (telemetry %2)").arg(Math.round(servoSlider.value)).arg(drone.servoAngle) }
                    }
                }

                GroupBox {
                    title: qsTr("Buzzer")
                    Layout.fillWidth: true
                    RowLayout {
                        anchors.fill: parent
                        Switch {
                            id: buzzSwitch
                            text: qsTr("On")
                            onCheckedChanged: drone.setBuzzer(checked)
                        }
                        Button {
                            text: qsTr("Beep 200ms")
                            onClicked: drone.beep(200)
                        }
                    }
                }
            }

            // Sensors
            GroupBox {
                title: qsTr("Sensors")
                Layout.fillWidth: true

                GridLayout {
                    anchors.fill: parent
                    columns: 4
                    columnSpacing: 20
                    rowSpacing: 10

                    Label { text: qsTr("Ultrasonic"); font.bold: true }
                    Label { text: drone.usCm < 0 ? qsTr("timeout") : (drone.usCm + " cm") }
                    Label { text: qsTr("US stop (cm)") }
                    SpinBox {
                        from: 0; to: 200; value: drone.usStopCm
                        onValueModified: drone.usStopCm = value
                    }

                    Label { text: qsTr("Line L A/D"); font.bold: true }
                    Label { text: drone.lineLA + " / " + drone.lineLD }
                    Label { text: qsTr("Line R A/D"); font.bold: true }
                    Label { text: drone.lineRA + " / " + drone.lineRD }

                    Label { text: qsTr("Line threshold") }
                    SpinBox {
                        from: 0; to: 1023; value: drone.lineThreshold
                        Layout.columnSpan: 3
                        onValueModified: drone.lineThreshold = value
                    }

                    Label { text: qsTr("Light A/D"); font.bold: true }
                    Label { text: drone.lightA + " / " + drone.lightD }
                    Label { text: qsTr("Light threshold") }
                    SpinBox {
                        from: 0; to: 1023; value: drone.lightThreshold
                        onValueModified: drone.lightThreshold = value
                    }

                    Label { text: qsTr("IR motion"); font.bold: true }
                    Label {
                        text: drone.ir ? qsTr("MOTION") : qsTr("clear")
                        color: drone.ir ? "#FFD54F" : "#B0BEC5"
                    }
                    Label { text: qsTr("Telem period ms") }
                    SpinBox {
                        from: 50; to: 2000; stepSize: 50; value: drone.telemMs
                        onValueModified: drone.telemMs = value
                    }

                    Label { text: qsTr("MPU accel"); font.bold: true }
                    Label {
                        text: qsTr("x=%1 y=%2 z=%3").arg(drone.ax).arg(drone.ay).arg(drone.az)
                        Layout.columnSpan: 3
                    }

                    Label { text: qsTr("MPU gyro"); font.bold: true }
                    Label {
                        text: qsTr("x=%1 y=%2 z=%3").arg(drone.gx).arg(drone.gy).arg(drone.gz)
                        Layout.columnSpan: 3
                    }

                    Label { text: qsTr("MPU temp"); font.bold: true }
                    Label { text: drone.tempC.toFixed(1) + " °C"; Layout.columnSpan: 3 }
                }
            }

            GroupBox {
                title: qsTr("Last reply")
                Layout.fillWidth: true
                Label {
                    anchors.fill: parent
                    text: drone.lastReply.length ? drone.lastReply : qsTr("(none)")
                    wrapMode: Text.Wrap
                }
            }

            RowLayout {
                Layout.fillWidth: true
                Button {
                    text: qsTr("Apply all CFG")
                    enabled: drone.connected
                    onClicked: drone.applyConfig()
                }
                Button {
                    text: qsTr("Force GET telemetry")
                    enabled: drone.connected
                    onClicked: drone.requestTelemetry()
                }
                Item { Layout.fillWidth: true }
            }
            }
        }
    }
}
