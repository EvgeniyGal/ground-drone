import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Controls.Material

ApplicationWindow {
    id: root
    width: 420
    height: 780
    visible: true
    title: qsTr("Ground Drone")
    Material.theme: Material.Dark
    Material.accent: Material.Teal

    property int speedLimit: 220

    function arcadeDrive(x, y) {
        // y forward negative on screen → invert
        const throttle = -y
        const steer = x
        let left = throttle + steer
        let right = throttle - steer
        const maxMag = Math.max(1, Math.abs(left), Math.abs(right))
        left = Math.round((left / maxMag) * speedLimit)
        right = Math.round((right / maxMag) * speedLimit)
        if (Math.abs(left) < 12) left = 0
        if (Math.abs(right) < 12) right = 0
        drone.setMotors(left, right)
    }

    header: ToolBar {
        RowLayout {
            anchors.fill: parent
            anchors.margins: 8
            Label {
                text: qsTr("Ground Drone")
                font.bold: true
                font.pixelSize: 18
            }
            Item { Layout.fillWidth: true }
            Label {
                text: tcpLink.status
                color: drone.connected ? "#7CFC9A" : "#FF8A80"
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            TextField {
                id: hostField
                Layout.fillWidth: true
                text: tcpLink.host
                placeholderText: qsTr("ESP IP (AP: 192.168.4.1)")
                onEditingFinished: tcpLink.host = text
            }
            SpinBox {
                from: 1; to: 65535; value: tcpLink.port
                editable: true
                onValueModified: tcpLink.port = value
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Button {
                text: drone.connected ? qsTr("Disconnect") : qsTr("Connect WiFi")
                highlighted: !drone.connected
                Layout.fillWidth: true
                onClicked: {
                    if (drone.connected)
                        tcpLink.disconnectFromDrone()
                    else {
                        tcpLink.host = hostField.text
                        tcpLink.connectToDrone()
                    }
                }
            }
            Button {
                text: qsTr("STOP")
                Material.background: Material.Red
                enabled: drone.connected
                onClicked: drone.stop()
            }
        }

        // Telemetry strip
        GridLayout {
            Layout.fillWidth: true
            columns: 2
            columnSpacing: 12
            rowSpacing: 4

            Label { text: qsTr("Distance") }
            Label { text: drone.usCm < 0 ? "—" : (drone.usCm + " cm"); font.bold: true }

            Label { text: qsTr("Line L/R") }
            Label { text: drone.lineLD + " / " + drone.lineRD }

            Label { text: qsTr("Light") }
            Label { text: drone.lightA + (drone.lightD ? " (D1)" : " (D0)") }

            Label { text: qsTr("IR") }
            Label {
                text: drone.ir ? qsTr("MOTION") : qsTr("clear")
                color: drone.ir ? "#FFD54F" : "#90A4AE"
            }

            Label { text: qsTr("MPU °C") }
            Label { text: drone.tempC.toFixed(1) }

            Label { text: qsTr("Accel Z") }
            Label { text: "" + drone.az }
        }

        RowLayout {
            Layout.fillWidth: true
            Label { text: qsTr("Servo") }
            Slider {
                id: servoSlider
                from: 0; to: 180; value: 90
                Layout.fillWidth: true
                enabled: drone.connected
                onMoved: drone.setServo(Math.round(value))
            }
            Label { text: Math.round(servoSlider.value) + "°"; Layout.preferredWidth: 36 }
        }

        RowLayout {
            Layout.fillWidth: true
            Button {
                text: qsTr("Beep")
                enabled: drone.connected
                onClicked: drone.beep(180)
            }
            Label { text: qsTr("Max speed") }
            Slider {
                from: 80; to: 255; value: speedLimit
                Layout.fillWidth: true
                onMoved: speedLimit = Math.round(value)
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            Joystick {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenter: parent.verticalCenter
                enabled: drone.connected
                opacity: drone.connected ? 1 : 0.4
                onMoved: (x, y) => {
                    if (drone.connected)
                        arcadeDrive(x, y)
                }
                onReleased: {
                    if (drone.connected)
                        drone.setMotors(0, 0)
                }
            }
        }

        Label {
            Layout.fillWidth: true
            text: qsTr("Join WiFi “GroundDrone” / drone1234, then Connect.")
            wrapMode: Text.Wrap
            color: "#90A4AE"
            font.pixelSize: 12
        }
    }
}
