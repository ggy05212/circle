#ifndef PIECANVASWIDGET_H
#define PIECANVASWIDGET_H

#include <QWidget>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QMap>
#include <QList>
#include <QColor>

struct PieSlice {
    QString label;
    double value = 0.0;
    double startAngle = 0.0;
    double spanAngle = 0.0;
    QColor color;
};

class PieChartWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal animationProgress READ animationProgress WRITE setAnimationProgress)

public:
    explicit PieChartWidget(QWidget *parent = nullptr);
    ~PieChartWidget() override;

    void setData(const QMap<QString, double> &data);
    void setCenterText(const QString &line1, const QString &line2);
    void setCenterTextLine1(const QString &text);
    void setCenterTextLine2(const QString &text);
    void setInnerRadiusRatio(double ratio);
    void setOuterRadiusRatio(double ratio);
    void setSliceColors(const QList<QColor> &colors);
    void setGrayColor(const QColor &color);
    void setInnerBorderWidth(qreal width);
    void setInnerBorderColor(const QColor &color);
    void setTotalValue(double val);
    void setAnimationDuration(int duration);
    void setAnimationEnabled(bool enabled);

    qreal animationProgress() const;

public slots:
    void setAnimationProgress(qreal progress);
    void startAnimation();

private:
    void updatePieChart();
    void calculatePieSlices();
    void drawPieSlice(QPainter &painter, const QRectF &rect,
                      double startAngle, double spanAngle, const QColor &color);
    void drawEmptyState(QPainter &painter);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QMap<QString, double> m_data;
    QMap<QString, double> m_currentData;
    QMap<QString, double> m_targetData;

    QList<PieSlice> m_slices;
    QList<QColor> m_sliceColors;

    QColor m_grayColor;
    QColor m_innerBorderColor;
    QColor m_centerTextColor1;
    QColor m_centerTextColor2;

    QString m_centerTextLine1;
    QString m_centerTextLine2;

    qreal m_innerRadiusRatio = 0.4;
    qreal m_outerRadiusRatio = 0.8;
    qreal m_rInnerBorderWidth = 2.0;
    double m_totalValue = 0.0;

    QRectF m_pieRect;
    QPropertyAnimation *m_animation = nullptr;
    qreal m_animationProgress = 1.0;
    bool m_animationEnabled = true;
    int m_animationDuration = 1000;
};

#endif // PIECANVASWIDGET_H
