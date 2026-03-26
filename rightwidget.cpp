//#include "ringwidget.h"
//#include <QPainter>
//#include <QtMath>

//RingWidget::RingWidget(QWidget *parent) : QWidget(parent)
//{
//    setMinimumSize(280, 280);
//}

//void RingWidget::setValues(QList<int> values, QList<QColor> colors)
//{
//    m_values = values;
//    m_colors = colors;
//    m_total = 0;
//    for (int v : m_values) m_total += v;
//    update();
//}

//void RingWidget::paintEvent(QPaintEvent *event)
//{
//    Q_UNUSED(event);
//    QPainter p(this);
//    p.setRenderHint(QPainter::Antialiasing);

//    int w = width();
//    int h = height();
//    int side = qMin(w, h);

//    QRectF rect(
//        w/2 - side/2 + 30,
//        h/2 - side/2 + 30,
//        side - 60,
//        side - 60
//    );

//    int startAngle = 90 * 16;

//    for (int i = 0; i < m_values.size(); ++i) {
//        if (m_total <= 0) break;

//        int span = 360 * 16 * m_values[i] / m_total;
//        QPen pen(m_colors[i]);
//        pen.setWidth(40);
//        p.setPen(pen);
//        p.drawArc(rect, startAngle, span);
//        startAngle += span;
//    }
//}
