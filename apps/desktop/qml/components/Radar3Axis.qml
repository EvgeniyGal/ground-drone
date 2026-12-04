import QtQuick
import QtQuick.Controls

Item {
    id: root
    property string title: "Radar"

    // Current raw values (e.g. MPU ax/ay/az)
    property real a0: 0
    property real a1: 0
    property real a2: 0

    // Scale for normalizing raw values into 0..1 radius
    property real scaleAbs: 20000

    width: 280
    height: 280

    Column {
        anchors.fill: parent
        spacing: 6

        Label {
            text: root.title
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            anchors.horizontalCenter: parent.horizontalCenter
            wrapMode: Text.NoWrap
        }

        Canvas {
            id: c
            width: parent.width
            height: parent.height - 24
            onPaint: {
                const ctx = getContext("2d");
                ctx.clearRect(0, 0, width, height);

                // Background
                ctx.fillStyle = "#0b1220";
                ctx.fillRect(0, 0, width, height);

                const cx = width / 2;
                const cy = height / 2;
                const rMax = Math.min(width, height) * 0.36;

                // Rings
                ctx.strokeStyle = "rgba(255,255,255,0.08)";
                ctx.lineWidth = 1;
                for (let k = 1; k <= 4; k++) {
                    const rr = (k / 4) * rMax;
                    ctx.beginPath();
                    ctx.arc(cx, cy, rr, 0, Math.PI * 2);
                    ctx.stroke();
                }

                function point(angleRad, vAbs) {
                    const t = Math.max(0, Math.min(1, vAbs / root.scaleAbs));
                    const rr = t * rMax;
                    return {
                        x: cx + Math.cos(angleRad) * rr,
                        y: cy - Math.sin(angleRad) * rr
                    };
                }

                // 3 axes at 0, 120, 240 degrees
                const ang0 = 0;
                const ang1 = 2 * Math.PI / 3;
                const ang2 = 4 * Math.PI / 3;

                const p0 = point(ang0, Math.abs(root.a0));
                const p1 = point(ang1, Math.abs(root.a1));
                const p2 = point(ang2, Math.abs(root.a2));

                // Axis lines
                ctx.strokeStyle = "rgba(255,255,255,0.18)";
                ctx.lineWidth = 2;
                function axis(angleRad) {
                    ctx.beginPath();
                    ctx.moveTo(cx, cy);
                    ctx.lineTo(cx + Math.cos(angleRad) * rMax, cy - Math.sin(angleRad) * rMax);
                    ctx.stroke();
                }
                axis(ang0); axis(ang1); axis(ang2);

                // Triangle
                ctx.fillStyle = "rgba(0,229,255,0.18)";
                ctx.strokeStyle = "rgba(0,229,255,0.95)";
                ctx.lineWidth = 2;
                ctx.beginPath();
                ctx.moveTo(p0.x, p0.y);
                ctx.lineTo(p1.x, p1.y);
                ctx.lineTo(p2.x, p2.y);
                ctx.closePath();
                ctx.fill();
                ctx.stroke();

                // Points
                function dot(p, col) {
                    ctx.fillStyle = col;
                    ctx.beginPath();
                    ctx.arc(p.x, p.y, 5, 0, Math.PI * 2);
                    ctx.fill();
                }
                dot(p0, "#00e5ff");
                dot(p1, "#7cfc00");
                dot(p2, "#ff6d00");

                // Labels
                ctx.fillStyle = "rgba(255,255,255,0.75)";
                ctx.font = "12px sans-serif";
                ctx.textAlign = "center";
                ctx.fillText("A0", cx + Math.cos(ang0) * rMax * 1.05, cy - Math.sin(ang0) * rMax * 1.05);
                ctx.fillText("A1", cx + Math.cos(ang1) * rMax * 1.05, cy - Math.sin(ang1) * rMax * 1.05);
                ctx.fillText("A2", cx + Math.cos(ang2) * rMax * 1.05, cy - Math.sin(ang2) * rMax * 1.05);
            }

            Connections {
                target: root
                function onA0Changed() { c.requestPaint() }
                function onA1Changed() { c.requestPaint() }
                function onA2Changed() { c.requestPaint() }
                function onScaleAbsChanged() { c.requestPaint() }
            }
        }
    }
}

