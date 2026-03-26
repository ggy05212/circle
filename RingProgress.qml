import QtQuick 2.12

Item {
    width: 500
    height: 500
    property real progress: 40

    // 背景半圆（180°）
    Canvas {
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d");
            ctx.clearRect(0,0,width,height);
            ctx.lineWidth = 12;
            ctx.strokeStyle = "#f0f0f0";
            ctx.lineCap = "round";
            ctx.beginPath();
            ctx.arc(width/2, height/2, width/2-10, Math.PI, Math.PI*2);
            ctx.stroke();
        }
    }

    // 进度半圆（左右双圆角）
    Canvas {
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d");
            ctx.clearRect(0,0,width,height);
            ctx.lineWidth = 12;
            ctx.lineCap = "round";
            ctx.strokeStyle = "#00aaff";

            var start = Math.PI;
            var end = start + Math.PI * progress / 100;

            ctx.beginPath();
            ctx.arc(width/2, height/2, width/2-10, start, end);
            ctx.stroke();
        }
    }

    // ====================== LCD数码管 —— 熄灭的段完全不显示 ======================
    Canvas {
        anchors.centerIn: parent
        width: 220
        height: 90
        property int val: Math.max(0, Math.min(100, parseInt(progress)))

        onPaint: {
            var ctx = getContext("2d");
            ctx.clearRect(0,0,width,height);
            drawNumber(ctx, val, width, height);
        }

        function drawSeg(ctx, x1,y1,x2,y2,on){
            if(!on) return; // 关键：不亮的段直接跳过，不绘制

            ctx.lineWidth = 8;
            ctx.lineCap = "round";
            ctx.strokeStyle = "#00aaff";
            ctx.beginPath();
            ctx.moveTo(x1,y1);
            ctx.lineTo(x2,y2);
            ctx.stroke();
        }

        function drawDigit(ctx, ox, oy, num){
            var s = [0,0,0,0,0,0,0];
            switch(num){
                case 0: s = [1,1,1,1,1,1,0]; break;
                case 1: s = [0,1,1,0,0,0,0]; break;
                case 2: s = [1,1,0,1,1,0,1]; break;
                case 3: s = [1,1,1,1,0,0,1]; break;
                case 4: s = [0,1,1,0,0,1,1]; break;
                case 5: s = [1,0,1,1,0,1,1]; break;
                case 6: s = [1,0,1,1,1,1,1]; break;
                case 7: s = [1,1,1,0,0,0,0]; break;
                case 8: s = [1,1,1,1,1,1,1]; break;
                case 9: s = [1,1,1,1,0,1,1]; break;
            }
            var w=30, h=50;
            drawSeg(ctx, ox+5,oy,  ox+w-5,oy,  s[0]);
            drawSeg(ctx, ox+w,oy+5,ox+w,oy+h/2-5,s[1]);
            drawSeg(ctx, ox+w,oy+h/2+5,ox+w,oy+h-5,s[2]);
            drawSeg(ctx, ox+5,oy+h,ox+w-5,oy+h,s[3]);
            drawSeg(ctx, ox,oy+h/2+5,ox,oy+h-5,s[4]);
            drawSeg(ctx, ox,oy+5,ox,oy+h/2-5,s[5]);
            drawSeg(ctx, ox+5,oy+h/2,ox+w-5,oy+h/2,s[6]);
        }

        function drawNumber(ctx, n, w, h){
            var d1 = Math.floor(n / 10);
            var d2 = n % 10;
            drawDigit(ctx, w/2-70, h/2-25, d1);
            drawDigit(ctx, w/2-15, h/2-25, d2);

            ctx.font = "bold 36px Arial";
            ctx.fillStyle = "#00aaff";
            ctx.textAlign = "left";
            ctx.fillText("%", w/2+40, h/2+10);
        }
    }
}
