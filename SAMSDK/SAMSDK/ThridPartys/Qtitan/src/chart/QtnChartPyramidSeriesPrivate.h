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
#ifndef QTN_CHARTPYRAMIDSERIESPRIVATE_H
#define QTN_CHARTPYRAMIDSERIESPRIVATE_H

#include "QtnChartSeriesPrivate.h"
#include "QtnChartPyramidSeries.h"
#include "QtnChartPointSeriesPrivate.h"
#include "QtnChartViewPrivate.h"

QTITAN_BEGIN_NAMESPACE

class ChartPyramidSeriesPrivate : public ChartSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPyramidSeries)
public:
    explicit ChartPyramidSeriesPrivate();
    virtual ~ChartPyramidSeriesPrivate();
public:
    void init();
public:
    virtual bool isViewSeries(ChartView* view) const = 0;
    virtual ChartView* createView(QObject* parent) = 0;
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
public:
    int m_gapSize;
    ChartBorder* m_border;
    ChartFillDrawHelper* m_fillHelper;
    int m_transparency;
    int m_depthPercent;

    ChartDataTablePrivate* m_data;
private:
    Q_DISABLE_COPY(ChartPyramidSeriesPrivate)
};

class ChartPyramidSeries2DPrivate : public ChartPyramidSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPyramidSeries2D)
public:
    explicit ChartPyramidSeries2DPrivate();
    virtual ~ChartPyramidSeries2DPrivate();
public:
    virtual bool isViewSeries(ChartView* view) const;
    virtual ChartView* createView(QObject* parent);
private:
    Q_DISABLE_COPY(ChartPyramidSeries2DPrivate)
};

class ChartPyramidSeries3DPrivate : public ChartPyramidSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPyramidSeries3D)
public:
    explicit ChartPyramidSeries3DPrivate();
    virtual ~ChartPyramidSeries3DPrivate();
public:
    virtual bool isViewSeries(ChartView* view) const;
    virtual ChartView* createView(QObject* parent);
public:
    bool m_isCircular;
    qreal m_angle;
//    int m_depthPercent;
private:
    Q_DISABLE_COPY(ChartPyramidSeries3DPrivate)
};

/* ChartPyramidSeriesItem */
class ChartPyramidSeriesItem : public ChartSeriesItem
{
    Q_OBJECT
public:
    ChartPyramidSeriesItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
    virtual ~ChartPyramidSeriesItem();

public:
    virtual void calculatePointLayout(const QRect& boundingRect);
    void calculateLabelLayout();
    QRectF internalBoundingRect() const;

protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual void paint(QPainter* p);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);

    bool calculateSeriesParams(const QRect& rectArea, qreal& sum, int& nonEmptyCount, QRectF& rectShape);
    void sortDataPoints(int screenPointIndex, QVector<ChartDataPoint*>& dataPointsSorted);
    int findDataPointIndex(ChartDataPoint* dataPoint) const;

public:
    void drawLegendComponent(QPainter* p, QRect boundingRect, const QColor& startColor, 
        const QColor& finalColor, const QColor& clrBorder);

protected:
    QRectF m_internalRect;
    QRectF m_maxDataLabelSize;
    int m_actualGapSize;
private:
    Q_DISABLE_COPY(ChartPyramidSeriesItem)
};

/* ChartPyramidSeriesPartItem */
class ChartPyramidSeriesPartItem : public ChartSeriesPointItem
{
public:
    enum Pyramid
    {
        pntHeight,
        pntOffsets,
        pntLeftTop,
        pntRightBottom,
    };
public:
    ChartPyramidSeriesPartItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual ~ChartPyramidSeriesPartItem();

public:
    void calculateBoundingRect();
    void calculatePyramidPoints(const QRectF& rectPyramid, qreal depth, qreal xCenterOffset, 
        qreal y1, qreal y2, QPointF& pointLeft, QPointF& pointRight);

    void setDataPointScreenPoint(int screenPointIndex, const QPointF& pt);
    QPointF dataPointScreenPoint(int screenPointIndex) const;

    QColor borderColor() const;

public:
    virtual QPointF markerPoint();

protected:
    virtual void paint(QPainter* p);
    void drawLegendComponent(QPainter* p, const QRect& boundingRect);

public:
    bool m_isValidRect;
    QPointF m_pointHeight;
    QPointF m_pointOffsets;
    QPointF m_pointLeftTop;
    QPointF m_pointRightBottom;
    QRectF m_rectBounds;
private:
    friend class ChartPyramidSeriesItem;
    Q_DISABLE_COPY(ChartPyramidSeriesPartItem)
};

class ChartPyramidView2DPrivate : public ChartViewPrivate
{
public:
    QTN_DECLARE_EX_PUBLIC(ChartPyramidView2D)
public:
    explicit ChartPyramidView2DPrivate(){}
    virtual ~ChartPyramidView2DPrivate(){}

public:
    virtual ChartViewItem* createItem(GraphicsItem* parent);
private:
    Q_DISABLE_COPY(ChartPyramidView2DPrivate)
};

class ChartPyramidView3DPrivate : public ChartViewPrivate
{
public:
    QTN_DECLARE_EX_PUBLIC(ChartPyramidView3D)
public:
    explicit ChartPyramidView3DPrivate(){}
    virtual ~ChartPyramidView3DPrivate(){}

public:
    virtual ChartViewItem* createItem(GraphicsItem* parent);
private:
    Q_DISABLE_COPY(ChartPyramidView3DPrivate)
};


/* ChartPyramidViewItem */
class ChartPyramidViewItem : public ChartViewItem
{
public:
    explicit ChartPyramidViewItem(ChartView* view, GraphicsItem* parent);
    virtual void calculateSeriesLayout();
private:
    Q_DISABLE_COPY(ChartPyramidViewItem)
};


/* ChartPyramidSeriesLabelPrivate */
class ChartPyramidSeriesLabelPrivate : public ChartSeriesLabelPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPyramidSeriesLabel)
public:
    explicit ChartPyramidSeriesLabelPrivate();
    virtual ~ChartPyramidSeriesLabelPrivate();

public:
    virtual GraphicsItem* createItem(ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
public:
    ChartPyramidSeriesLabel::Position m_nPosition;
private:
    Q_DISABLE_COPY(ChartPyramidSeriesLabelPrivate)
};

/* ChartPyramidSeriesLabelItem */
class ChartPyramidSeriesLabelItem : public ChartSeriesLabelItem
{
public:
    ChartPyramidSeriesLabelItem(ChartSeriesLabel* label, ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);

protected:
    virtual void calculateLayout();
    virtual void paint(QPainter* p);

protected:
    ChartPyramidSeriesLabel::Position position() const;
private:
    Q_DISABLE_COPY(ChartPyramidSeriesLabelItem)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPYRAMIDSERIESPRIVATE_H
