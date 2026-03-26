#include "CustomDonutChart.h"
#include <QPainter>
#include <QResizeEvent>
#include <QtMath>
#include <QDebug>

PieChartWidget::PieChartWidget(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_OpaquePaintEvent, false);
    setAttribute(Qt::WA_TranslucentBackground);
    setMinimumSize(250, 250);

    m_sliceColors << QColor(255,0,128)
                  << QColor(0,209,230)
                  << QColor(255,205,86)
                  << QColor(75,192,192)
                  << QColor(153,102,255)
                  << QColor(255,159,64);

    m_centerTextColor1 = QColor("#00c6ff");
    m_centerTextColor2 = QColor("#00ffaa");
    m_innerBorderColor = QColor("#00c6ff");
    m_grayColor = QColor(0,30,60);
    m_grayColor.setAlphaF(0.8);

    m_animation = new QPropertyAnimation(this, "animationProgress", this);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
    m_animation->setDuration(m_animationDuration);

    connect(m_animation, &QPropertyAnimation::valueChanged, this, [this](){
        update();
    });

    connect(m_animation, &QPropertyAnimation::finished, this, [this](){
        m_currentData = m_targetData;
        m_data = m_targetData;
        updatePieChart();
    });
}

PieChartWidget::~PieChartWidget() = default;

qreal PieChartWidget::animationProgress() const {
    return m_animationProgress;
}

void PieChartWidget::setData(const QMap<QString, double> &data) {
    m_targetData = data;

    if (m_animationEnabled && m_animation) {
        if (m_currentData.isEmpty()) {
            m_currentData = data;
            m_data = data;
            m_animationProgress = 1.0;
            updatePieChart();
            return;
        }

        if (m_animation->state() == QAbstractAnimation::Running)
            m_animation->stop();

        startAnimation();
    } else {
        m_currentData = data;
        m_data = data;
        m_animationProgress = 1.0;
        updatePieChart();
    }
}

void PieChartWidget::setAnimationProgress(qreal progress) {
    m_animationProgress = qBound(0.0, progress, 1.0);

    QMap<QString, double> interpolated;
    auto itCur = m_currentData.begin();
    auto itTar = m_targetData.begin();

    while (itCur != m_currentData.end() && itTar != m_targetData.end()) {
        double v = itCur.value() + (itTar.value() - itCur.value()) * m_animationProgress;
        interpolated[itCur.key()] = v;
        ++itCur; ++itTar;
    }

    m_data = interpolated;
    calculatePieSlices();
    update();
}

void PieChartWidget::startAnimation() {
    m_animation->stop();
    m_animation->setStartValue(0.0);
    m_animation->setEndValue(1.0);
    m_animation->start();
}

void PieChartWidget::calculatePieSlices() {
    m_slices.clear();
    if (m_totalValue <= 0) return;

    double currentAngle = 90.0;
    int colorIndex = 0;

    for (auto it = m_data.begin(); it != m_data.end(); ++it) {
        PieSlice slice;
        slice.label = it.key();
        slice.value = it.value();
        slice.startAngle = currentAngle;
        slice.spanAngle = -(slice.value / m_totalValue) * 360.0;
        slice.color = m_sliceColors[colorIndex % m_sliceColors.size()];
        m_slices.append(slice);
        currentAngle += slice.spanAngle;
        colorIndex++;
    }
}

void PieChartWidget::drawPieSlice(QPainter &painter, const QRectF &rect,
                                  double sAngle, double span, const QColor &color)
{
    QPainterPath path;
    path.arcMoveTo(rect, sAngle);
    path.arcTo(rect, sAngle, span);

    qreal innerR = qMin(rect.width(), rect.height())/2 * m_innerRadiusRatio + m_rInnerBorderWidth;
    QRectF innerRect(rect.center().x() - innerR, rect.center().y() - innerR, innerR*2, innerR*2);
    path.arcTo(innerRect, sAngle + span, -span);
    path.closeSubpath();

    painter.fillPath(path, color);
}

void PieChartWidget::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    if (m_totalValue <= 0 || m_data.isEmpty()) {
        drawEmptyState(painter);
        return;
    }

    // 绘制灰色背景
    double used = 0;
    for (const auto& s : m_slices) used += s.spanAngle;
    if (used < 360) drawPieSlice(painter, m_pieRect, 90 + used, 360 - used, m_grayColor);

    // 绘制扇形
    for (const auto& slice : m_slices) {
        drawPieSlice(painter, m_pieRect, slice.startAngle, slice.spanAngle, slice.color);
    }

    // 内圆边框
    qreal innerR = qMin(m_pieRect.width(), m_pieRect.height())/2 * m_innerRadiusRatio;
    QRectF innerCircle(m_pieRect.center().x()-innerR, m_pieRect.center().y()-innerR, innerR*2, innerR*2);
    painter.setPen(QPen(m_innerBorderColor, m_rInnerBorderWidth));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(innerCircle);

    // 中心文字
    painter.setPen(m_centerTextColor1);
    QFont f1 = font(); f1.setBold(true); f1.setPointSize(22);
    painter.setFont(f1);
    QRectF topRect = innerCircle.adjusted(0,0,0,-innerCircle.height()/2);
    painter.drawText(topRect, Qt::AlignBottom|Qt::AlignHCenter, m_centerTextLine1);

    painter.setPen(m_centerTextColor2);
    QFont f2 = font(); f2.setPointSize(14);
    painter.setFont(f2);
    QRectF botRect = innerCircle.adjusted(0,innerCircle.height()/2,0,0);
    painter.drawText(botRect, Qt::AlignTop|Qt::AlignHCenter, m_centerTextLine2);
}

void PieChartWidget::resizeEvent(QResizeEvent *ev) {
    QWidget::resizeEvent(ev);
    int s = qMin(width(), height());
    m_pieRect = QRectF((width()-s)/2.0, (height()-s)/2.0, s, s);
}

void PieChartWidget::drawEmptyState(QPainter &p) {
    p.setPen(Qt::gray);
    p.drawText(rect(), Qt::AlignCenter, "无数据");
}

// 以下为自动生成的 setter 方法
void PieChartWidget::setCenterText(const QString &line1, const QString &line2) {
    m_centerTextLine1 = line1; m_centerTextLine2 = line2; update(); }
void PieChartWidget::setCenterTextLine1(const QString &text) {
    m_centerTextLine1 = text; update(); }
void PieChartWidget::setCenterTextLine2(const QString &text) {
    m_centerTextLine2 = text; update(); }
void PieChartWidget::setInnerRadiusRatio(double ratio) {
    m_innerRadiusRatio = qBound(0.0, ratio, 1.0); update(); }
void PieChartWidget::setOuterRadiusRatio(double ratio) {
    m_outerRadiusRatio = qBound(0.0, ratio, 1.0); update(); }
void PieChartWidget::setSliceColors(const QList<QColor> &colors) {
    m_sliceColors = colors; calculatePieSlices(); update(); }
void PieChartWidget::setGrayColor(const QColor &color) {
    m_grayColor = color; update(); }
void PieChartWidget::setInnerBorderWidth(qreal width) {
    m_rInnerBorderWidth = width; update(); }
void PieChartWidget::setInnerBorderColor(const QColor &color) {
    m_innerBorderColor = color; update(); }
void PieChartWidget::setTotalValue(double val) {
    m_totalValue = val; updatePieChart(); }
void PieChartWidget::setAnimationDuration(int duration) {
    m_animationDuration = duration; if(m_animation) m_animation->setDuration(duration); }
void PieChartWidget::setAnimationEnabled(bool enabled) {
    m_animationEnabled = enabled; }
void PieChartWidget::updatePieChart() {
    calculatePieSlices(); update(); }
