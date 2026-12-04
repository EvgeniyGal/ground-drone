import QtQuick

Item {
    id: root
    width: 220
    height: 220

    property real stickX: 0   // -1..1
    property real stickY: 0   // -1..1
    property real maxRadius: width * 0.38

    signal moved(real x, real y)
    signal released()

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        color: "#1B2838"
        border.color: "#3D5A73"
        border.width: 2

        Rectangle {
            id: knob
            width: root.width * 0.32
            height: width
            radius: width / 2
            color: "#26A69A"
            x: (root.width - width) / 2 + stickX * maxRadius
            y: (root.height - height) / 2 + stickY * maxRadius
        }

        MultiPointTouchArea {
            anchors.fill: parent
            maximumTouchPoints: 1
            touchPoints: [ TouchPoint { id: tp } ]

            onTouchUpdated: {
                if (!tp.pressed) {
                    stickX = 0
                    stickY = 0
                    root.moved(0, 0)
                    root.released()
                    return
                }
                const cx = width / 2
                const cy = height / 2
                let dx = tp.x - cx
                let dy = tp.y - cy
                const dist = Math.sqrt(dx * dx + dy * dy)
                if (dist > maxRadius) {
                    dx *= maxRadius / dist
                    dy *= maxRadius / dist
                }
                stickX = dx / maxRadius
                stickY = dy / maxRadius
                root.moved(stickX, stickY)
            }
        }
    }
}
