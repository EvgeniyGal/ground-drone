import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Controls.Material
import "components"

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

    // --- Telemetry visualization buffers ---
    property int historySize: 160
    property var usHist: []
    property var lineHist: []
    property var lightHist: []
    property var tempHist: []
    property var motorLHist: []
    property var motorRHist: []
    property var accelMagHist: []

    ListModel { id: telemetryModel }

    function pushHist(arr, v) {
        arr.push(v)
        if (arr.length > historySize)
            arr.shift()
    }

    function initIfNeeded() {
        if (usHist.length === 0) {
            usHist = []
            lineHist = []
            lightHist = []
            tempHist = []
            motorLHist = []
            motorRHist = []
            accelMagHist = []
        }
    }

    Connections {
        target: drone
        function onTelemetryChanged() {
            initIfNeeded()

            pushHist(usHist, drone.usCm < 0 ? null : drone.usCm)
            pushHist(lineHist, (drone.lineLA + drone.lineRA) / 2)
            pushHist(lightHist, drone.lightA)
            pushHist(tempHist, drone.tempC)
            pushHist(motorLHist, drone.motorL)
            pushHist(motorRHist, drone.motorR)

            const mag = Math.sqrt(drone.ax * drone.ax + drone.ay * drone.ay + drone.az * drone.az)
            pushHist(accelMagHist, mag)

            // Mutating JS arrays doesn't always trigger QML change notifications.
            // Force a new array reference so Canvas charts repaint.
            usHist = usHist.slice()
            lineHist = lineHist.slice()
            lightHist = lightHist.slice()
            tempHist = tempHist.slice()
            motorLHist = motorLHist.slice()
            motorRHist = motorRHist.slice()
            accelMagHist = accelMagHist.slice()

            telemetryModel.append({
                us: drone.usCm,
                lineLD: drone.lineLD,
                lineRD: drone.lineRD,
                lightD: drone.lightD,
                ir: drone.ir,
                motorL: drone.motorL,
                motorR: drone.motorR,
                tempC: drone.tempC
            })
            if (telemetryModel.count > 120)
                telemetryModel.remove(0)
        }
    }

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
                title: qsTr("Live Charts / Radar / Data")
                Layout.fillWidth: true

                GridLayout {
                    anchors.fill: parent
                    columns: 2
                    columnSpacing: 16
                    rowSpacing: 16

                    TimeSeriesChart {
                        Layout.columnSpan: 1
                        title: qsTr("Distance (cm)")
                        values: usHist
                        minValue: 0
                        maxValue: 200
                        lineColor: "#7cfc9a"
                    }

                    TimeSeriesChart {
                        title: qsTr("MPU Temp (°C)")
                        values: tempHist
                        minValue: 0
                        maxValue: 60
                        lineColor: "#c5cae9"
                    }

                    TimeSeriesChart {
                        title: qsTr("Line avg (A0)")
                        values: lineHist
                        minValue: 0
                        maxValue: 1023
                        lineColor: "#00e5ff"
                    }

                    TimeSeriesChart {
                        title: qsTr("Photoresistor (A0)")
                        values: lightHist
                        minValue: 0
                        maxValue: 1023
                        lineColor: "#ffd54f"
                    }

                    TimeSeriesChart {
                        title: qsTr("Motor L speed")
                        values: motorLHist
                        minValue: -255
                        maxValue: 255
                        lineColor: "#42a5f5"
                    }

                    TimeSeriesChart {
                        title: qsTr("Motor R speed")
                        values: motorRHist
                        minValue: -255
                        maxValue: 255
                        lineColor: "#ff6d00"
                    }

                    TimeSeriesChart {
                        title: qsTr("Accel magnitude")
                        values: accelMagHist
                        minValue: 0
                        maxValue: 40000
                        lineColor: "#26A69A"
                        Layout.columnSpan: 2
                    }

                    Radar3Axis {
                        title: qsTr("MPU axis radar (|ax|/|ay|/|az|)")
                        a0: drone.ax
                        a1: drone.ay
                        a2: drone.az
                        Layout.columnSpan: 1
                    }

                    TelemetryLog {
                        title: qsTr("Telemetry (last frames)")
                        model: telemetryModel
                        Layout.columnSpan: 1
                    }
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
