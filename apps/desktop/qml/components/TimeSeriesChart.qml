import QtQuick
import QtQuick.Controls

Item {
    id: root

    // One simple rolling chart drawn with Canvas.
    // `values` can contain null/undefined to create gaps.
    property string title: ""
    property var values: []
    property real minValue: 0
    property real maxValue: 100
    property color lineColor: "#00e5ff"

    // Visual tuning
    property int gridCount: 4

    // Layout defaults
    width: 520
    height: 160

    Column {
        anchors.fill: parent
        spacing: 6

        Label {
            text: root.title
            font.bold: true
            elide: Text.ElideRight
        }

        Canvas {
            id: canvas
            anchors.left: parent.left
            anchors.right: parent.right
            height: parent.height - 26
            onPaint: {
                const ctx = getContext("2d");
                ctx.clearRect(0, 0, width, height);

                // Background
                ctx.fillStyle = "#0b1220";
                ctx.fillRect(0, 0, width, height);

                // Guard
                if (!root.values || root.values.length < 2 || root.maxValue <= root.minValue) return;

                // Grid
                ctx.strokeStyle = "rgba(255,255,255,0.08)";
                ctx.lineWidth = 1;
                for (let i = 0; i <= gridCount; i++) {
                    const y = i * height / gridCount;
                    ctx.beginPath();
                    ctx.moveTo(0, y);
                    ctx.lineTo(width, y);
                    ctx.stroke();
                }

                // Polyline
                const n = root.values.length;
                const range = root.maxValue - root.minValue;
                ctx.strokeStyle = root.lineColor;
                ctx.lineWidth = 2;
                ctx.beginPath();
                let started = false;

                for (let i = 0; i < n; i++) {
                    const v = root.values[i];
                    if (v === null || v === undefined) {
                        started = false;
                        continue;
                    }
                    const vv = Math.max(root.minValue, Math.min(root.maxValue, v));
                    const x = (i / (n - 1)) * width;
                    const y = (1.0 - (vv - root.minValue) / range) * height;

                    if (!started) {
                        ctx.moveTo(x, y);
                        started = true;
                    } else {
                        ctx.lineTo(x, y);
                    }
                }
                ctx.stroke();

                // Latest marker
                const last = root.values[n - 1];
                if (last !== null && last !== undefined) {
                    const vv = Math.max(root.minValue, Math.min(root.maxValue, last));
                    const x = width;
                    const y = (1.0 - (vv - root.minValue) / range) * height;
                    ctx.fillStyle = root.lineColor;
                    ctx.beginPath();
                    ctx.arc(x, y, 4, 0, Math.PI * 2);
                    ctx.fill();
                }
            }
        }
    }

    onValuesChanged: canvas.requestPaint()
}

