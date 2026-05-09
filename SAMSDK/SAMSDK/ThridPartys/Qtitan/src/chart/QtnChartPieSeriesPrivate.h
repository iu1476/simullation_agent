/****************************************************************************
**
** Qtitan Library by Developer Machines (Charts and Diagrams for Qt.C++)
** 
** Copyright (c) 2009-2022 Developer Machines (https://www.devmachines.com)
**           ALL RIGHTS RESERVED
** 
**  The entire contents of this file is protected by copyright law and
**  international treaties. Unauthorized reproduction, reverse-engineering
**  and distribution of all or any portion of the code contained in this
**  file is strictly prohibited and may result in severe civil and 
**  criminal penalties and will be prosecuted to the maximum extent 
**  possible under the law.
**
**  RESTRICTIONS
**
**  THE SOURCE CODE CONTAINED WITHIN THIS FILE AND ALL RELATED
**  FILES OR ANY PORTION OF ITS CONTENTS SHALL AT NO TIME BE
**  COPIED, TRANSFERRED, SOLD, DISTRIBUTED, OR OTHERWISE MADE
**  AVAILABLE TO OTHER INDIVIDUALS WITHOUT WRITTEN CONSENT
**  AND PERMISSION FROM DEVELOPER MACHINES
**
**  CONSULT THE END USER LICENSE AGREEMENT FOR INFORMATION ON
**  ADDITIONAL RESTRICTIONS.
**
****************************************************************************/
#ifndef QTN_CHARTPIESERIESPRIVATE_H
#define QTN_CHARTPIESERIESPRIVATE_H

#include "QtnChartView.h"
#include "QtnChartViewPrivate.h"
#include "QtnChartSeriesPrivate.h"
#include "QtnChartPieSeries.h"
#include "QtnChartPointSeriesPrivate.h"
#include "QtnChartMath.h"


QTITAN_BEGIN_NAMESPACE

/* ChartPieModelControllerPrivate */   
class ChartPieModelControllerPrivate : public ChartModelControllerPrivate
{
    Q_OBJECT
public:
    explicit ChartPieModelControllerPrivate();
    virtual ~ChartPieModelControllerPrivate();
protected:
    ChartPieSeries2D* downCastSeries() const;
protected:
    virtual void reloadData();
    virtual void modelChanged(QModelIndex topLeft, QModelIndex bottomRight);
private:
    Q_DISABLE_COPY(ChartPieModelControllerPrivate)
};

class ChartEllipse;
/* ChartPieDrawHelper */
class ChartPieDrawHelper
{
public:
    class BoundingRect
    {
    public:
        BoundingRect() { xMin = INT_MAX, xMax = -INT_MAX, yMin = INT_MAX, yMax = -INT_MAX; }
    public:
        void update(const QPointF& point)
        {
            xMax = qMax(xMax, point.x()); yMax = qMax(yMax, point.y());
            xMin = qMin(xMin, point.x()); yMin = qMin(yMin, point.y());
        }
    public:
        qreal xMin, xMax, yMin, yMax;
    };

public:
    ChartPieDrawHelper(ChartPieSeries* series, qreal beginAngle, qreal endAngle, const ChartEllipse& ellipse, int depthPercent, int holePercent);
public:
    QPointF calculateCenter(const QPointF& basePoint) const;
public:
    void drawPie(QPainter* p, const QColor color, const QColor color2, const QPointF& basePoint);
    void drawBoundedPie(QPainter* p, const QColor color, int thickness, const QPointF& basePoint);
    void drawTorus(QPainter* p, const QColor color, const QColor color2);

    qreal halfAngle() const;
    qreal beginAngle() const;
    qreal sweepAngle() const;

    QPointF endPoint() const;
    QPointF startPoint() const;

    QPointF centerPoint() const;
    QRectF boundingRect() const;

    int holePercent() const;
    qreal calcAxisPercent(qreal factor);
protected:
    void updateBoundingRect();
    void updateBoundingRect(ChartEllipse& ellipse, BoundingRect& boundingRect);
protected:
    ChartPieSeries* m_series;
    ChartEllipse m_ellipse;
    qreal m_beginAngle;
    qreal m_sweepAngle;
    qreal m_depth;
    int m_holePercent;
    QRectF m_boundingRect;
};

/* ChartPieView2DPrivate */
class ChartPieView2DPrivate : public ChartViewPrivate
{
public:
    QTN_DECLARE_EX_PUBLIC(ChartPieView2D)
public:
    explicit ChartPieView2DPrivate(){}
public:
    virtual ChartViewItem* createItem(GraphicsItem* parent);
private:
    Q_DISABLE_COPY(ChartPieView2DPrivate)
};

/* ChartPieView3DPrivate */
class ChartPieView3DPrivate : public ChartViewPrivate
{
public:
    QTN_DECLARE_EX_PUBLIC(ChartPieView3D)
public:
    explicit ChartPieView3DPrivate() : m_aspectAngle(45) {}
public:
    virtual ChartViewItem* createItem(GraphicsItem* parent);
private:
    int m_aspectAngle;
private:
    Q_DISABLE_COPY(ChartPieView3DPrivate)
};

/* ChartPieSeriesSliceItem */
class ChartPieSeriesSliceItem : public ChartSeriesPointItem
{
    Q_OBJECT
public:
    explicit ChartPieSeriesSliceItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual ~ChartPieSeriesSliceItem();
public:
    ChartPieDrawHelper* pieDrawHelper() const;
    QPointF basePoint() const;
    void calculateLayout(qreal& angle);
protected:
    virtual void paint(QPainter* p);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
public:
    ChartPieDrawHelper* m_pieDrawHelper;
    QPointF m_basePoint;
    qreal m_value;
private:
    friend class ChartPieSeriesItem;
    Q_DISABLE_COPY(ChartPieSeriesSliceItem)
};

/* ChartPie3DSeriesSliceItem */
class ChartPie3DSeriesSliceItem : public ChartPieSeriesSliceItem
{
    Q_OBJECT
public:
    enum ScreenPntId
    {
        PntStartId = 0,
        PntEndId = 1,
        PntAnglesId = 2,
        PntRadiusId = 3,
        PntCenterId = 4,
        PntHeightId = 5,
        PntDiagramCenter = 6,
    };
public:
    explicit ChartPie3DSeriesSliceItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual ~ChartPie3DSeriesSliceItem();
public:
    void calcScreenPointsSlice(const QPointF& pntCenter, qreal& startAngle, qreal radiusX, qreal radiusY, qreal pieExplosion, qreal sum, qreal pieArea, qreal height);
public:
    QPointF markerPoint() const;
    QPointF screenPoint(int screenPointIndex) const;
protected:
    bool isEmptyScreenPoints() const;
    void setScreenPoint(int screenPointIndex, const QPointF& pt);
    void removeAllScreenPoints();
protected:
    void prepareDataDrawing(QPainter* p, ChartDataPoint* dataPoint, bool isExplosion, int excludeFlag = 0);
protected:
    virtual void paint(QPainter* p);
protected:
    QMap<int, QPointF> m_screenPoints;
private:
    friend class ChartPieSeriesItem;
    Q_DISABLE_COPY(ChartPie3DSeriesSliceItem)
};

class GraphicsItem;
class ChartViewItem;
/* ChartPieSeriesItem */
class ChartPieSeriesItem : public ChartSeriesItem
{
public:
    explicit ChartPieSeriesItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
    virtual ~ChartPieSeriesItem();
public:
    void calculatePointLayout(const QRect& boundingRect);
    void calculateLabelLayout();

    QRectF internalBoundingRect() const;
    virtual void calcInternalArea(const QRectF& boundingRect);
protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual void paint(QPainter* p);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
    virtual bool hitTest(const QPoint& pt, ChartHitInfo* hitInfo, unsigned long hitInfoFlags);

    qreal calculateAmountValues() const;
    void setupValuesSlices(qreal sum);
    void calculateValues();
    void calcScreenPoints(const QRectF& boundingRect);
    void sortedDataDrawing(QPainter* p);
protected:
    QRectF m_internalRect; 
private:
    Q_DISABLE_COPY(ChartPieSeriesItem)
};

class ChartPieModelController;
/* ChartPieSeriesPrivate */
class ChartPieSeriesPrivate : public ChartSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPieSeries)
public:
    explicit ChartPieSeriesPrivate();
    virtual ~ChartPieSeriesPrivate();
public:
    void init();
public:
    ChartDataTablePrivate* m_data;
    ChartModelController* m_dataSource;
    ChartBorder* m_border;
    int m_holePercent;
    int m_heightPercent;
    int m_explodedRelativeSize;
    int m_rotation;
    int m_aspectAngle;
    bool m_isSeries3D;
private:
    Q_DISABLE_COPY(ChartPieSeriesPrivate)
};

/* ChartPieSeries2DPrivate */
class ChartPieSeries2DPrivate : public ChartPieSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPieSeries2D)
public:
    explicit ChartPieSeries2DPrivate();
    virtual ~ChartPieSeries2DPrivate();
public:
    void init();
public:
    virtual ChartView* createView(QObject* parent);
    virtual bool isViewSeries(ChartView* view) const;
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
private:
    Q_DISABLE_COPY(ChartPieSeries2DPrivate)
};

/* ChartDoughnutSeries2DPrivate */
class ChartDoughnutSeries2DPrivate : public ChartPieSeries2DPrivate
{
public:
    QTN_DECLARE_EX_PUBLIC(ChartDoughnutSeries2D)
public:
    explicit ChartDoughnutSeries2DPrivate();
    virtual ~ChartDoughnutSeries2DPrivate();
private:
    Q_DISABLE_COPY(ChartDoughnutSeries2DPrivate)
};

/* ChartPieSeries3DPrivate */
class ChartPieSeries3DPrivate : public ChartPieSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPieSeries3D)
public:
    explicit ChartPieSeries3DPrivate();
    virtual ~ChartPieSeries3DPrivate();
public:
    void init();
public:
    virtual ChartView* createView(QObject* parent);
    virtual bool isViewSeries(ChartView* view) const;
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
public:
    int m_aspectAngle;
private:
    Q_DISABLE_COPY(ChartPieSeries3DPrivate)
};

/* ChartDoughnutSeries3DPrivate */
class ChartDoughnutSeries3DPrivate : public ChartDoughnutSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPieSeries3D)
public:
    explicit ChartDoughnutSeries3DPrivate();
    virtual ~ChartDoughnutSeries3DPrivate();
public:
    void init();
public:
    virtual ChartView* createView(QObject* parent);
    virtual bool isViewSeries(ChartView* view) const;
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
public:
    int m_aspectAngle;
private:
    Q_DISABLE_COPY(ChartDoughnutSeries3DPrivate)
};


/* ChartPieViewItem */
class ChartPieViewItem : public ChartViewItem
{
    Q_OBJECT
public:
    explicit ChartPieViewItem(ChartView* view, GraphicsItem* parent);
    virtual void calculateSeriesLayout();
private:
    Q_DISABLE_COPY(ChartPieViewItem)
};

/* ChartSliceLabelItem */
class ChartSliceLabelItem : public ChartSeriesLabelItem
{
public:
    explicit ChartSliceLabelItem(ChartSeriesLabel* label, ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
private:
    bool prepareDataToCalcDataPointLabelRect(const QRectF& rectDiagram, QSizeF& szDataLabel, QPointF& ptMarkerPos, QRectF& rectBounds);

    bool calcDataPointLabelDropLine(const QRectF& rectDataLabel, const QPointF& pntDropEnd, QPointF& pntStart,
        QPointF& pntLabelUnderline, bool calcUnderlinePosition, bool dataLabelHasBorder, bool dropLineToMarker);
protected:
    virtual void calculateLayout();
    virtual void paint(QPainter* p);
protected:
    ChartPieSeriesLabel::PieLabelPosition position() const;
protected:
    QPointF m_pntLabelLineStart;
    QPointF m_pntLabelLineEnd;
    QPointF m_pntLabelUnderline;
    QRectF m_rectDataLabel;
    qreal m_lineAngle;

private:
    Q_DISABLE_COPY(ChartSliceLabelItem)
};

/* ChartPieSeriesLabelPrivate */
class ChartPieSeriesLabelPrivate : public ChartSeriesLabelPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPieSeriesLabel)
public:
    explicit ChartPieSeriesLabelPrivate();
    virtual ~ChartPieSeriesLabelPrivate();
public:
    virtual GraphicsItem* createItem(ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
public:
    ChartPieSeriesLabel::PieLabelPosition m_position;
private:
    Q_DISABLE_COPY(ChartPieSeriesLabelPrivate)
};

/* ChartPieLabelsItem */
class ChartPieLabelsItem : public GraphicsItem
{
public:
    explicit ChartPieLabelsItem(GraphicsItem* parentItem);
public:
    void addLabelRectangle(QRectF& rc);
    QPointF calculateOffset(qreal lineAngle, const QRectF& rc);
    virtual void paint(QPainter* p);
protected:
    QVector<QRectF> m_arrLabels;
private:
    Q_DISABLE_COPY(ChartPieLabelsItem)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPIESERIESPRIVATE_H
