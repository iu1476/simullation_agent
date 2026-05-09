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
#ifndef QTN_CHARTBARSERIESPRIVATE_H
#define QTN_CHARTBARSERIESPRIVATE_H

#include "QtitanDef.h"
#include "QtnChartBarSeries.h"
#include "QtnChartSeries2DPrivate.h"
#include "QtnChartPointSeriesPrivate.h"

QTITAN_BEGIN_NAMESPACE

/* ChartBarModelControllerPrivate */   
class ChartBarModelControllerPrivate: public ChartModelControllerPrivate
{
    Q_OBJECT
public:
    explicit ChartBarModelControllerPrivate();
    virtual ~ChartBarModelControllerPrivate();
private:
    virtual void reloadData();
    virtual void modelChanged(QModelIndex topLeft, QModelIndex bottomRight);
protected:
    ChartBarSeries2D* downCastSeries() const;
};


/* ChartBarSeries2DPrivate */
class ChartBarSeries2DPrivate : public ChartSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartBarSeries2D)
public:
    explicit ChartBarSeries2DPrivate();
    ~ChartBarSeries2DPrivate();
public:
    void init();
public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
    virtual void correctAxisSideMargins(ChartAxis* axis, qreal minValue, qreal maxValue, qreal& correction);
    virtual int defaultShadowAngle() const;
public:
    ChartModelController* m_dataSource;
    ChartFillDrawHelper* m_fillHelper;
    ChartBorder* m_border;
    bool m_sideBySide;
    qreal m_barWidth;
    int m_barDistanceFixed;
    int m_transparency;
};

/* ChartBarSeriesItem */
class ChartBarSeriesItem : public Chart2DViewSeriesItem
{
public:
    ChartBarSeriesItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
protected:
    ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
    void beforeUpdateRange();
protected:
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
protected:
    int m_barCount;
    int m_barIndex;
    bool m_firstStack;
private:
    friend class ChartBarSeriesPointItem;
};


/* ChartStackedBarSeriesItem */
class ChartStackedBarSeriesItem : public ChartBarSeriesItem
{
public:
    ChartStackedBarSeriesItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
    virtual ~ChartStackedBarSeriesItem();
protected:
    ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
    void updateRange();
protected:
    friend class ChartStackedBarSeriesPointItem;
};

/* ChartBarSeriesPointItem */
class ChartBarSeriesPointItem : public ChartSeriesPointItem
{
public:
    ChartBarSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
public:
    virtual QRectF getScreenRect() const;
public:
    virtual void paint(QPainter* p);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
    virtual bool hitTest(const QPoint& pt, ChartHitInfo* hitInfo, unsigned long hitInfoFlags);
};

/* ChartStackedBarSeriesPointItem */
class ChartStackedBarSeriesPointItem : public ChartBarSeriesPointItem
{
public:
    ChartStackedBarSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
public:
    QRectF getScreenRect() const;
public:
    virtual void paint(QPainter* p);
protected:
    qreal m_valueFrom;
    qreal m_valueTo;
    friend class ChartStackedBarSeriesItem;
};

/* ChartBarSeriesLabelItem */
class ChartBarSeriesLabelItem : public Chart2DViewSeriesLabelItem
{
public:
    ChartBarSeriesLabelItem(ChartSeriesLabel* label, ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
public:
    virtual QPointF locationPoint() const;
    virtual qreal locationAngle() const;
    virtual void paint(QPainter* p);
    void calculateLayout();
};

/* ChartStackedBarSeries2DPrivate */
class ChartStackedBarSeries2DPrivate : public ChartBarSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartStackedBarSeries2D)
public:
    explicit ChartStackedBarSeries2DPrivate();
    ~ChartStackedBarSeries2DPrivate();
public:
    void init();
public:
    virtual ChartView* createView(QObject* parent);
    virtual bool isSeriesView(ChartView* view) const;
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
    virtual void correctAxisSideMargins(ChartAxis* axis, qreal minValue, qreal maxValue, qreal& correction);
public:
    qreal m_stackHeight;
    int m_stackGroup;
};

/* ChartStackedBarSeries2DPrivate */
class ChartBarSeriesLabelPrivate : public ChartSeriesLabelPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartBarSeriesLabel)
public:
    explicit ChartBarSeriesLabelPrivate();
    virtual ~ChartBarSeriesLabelPrivate();
    virtual GraphicsItem* createItem(ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
public:
    ChartBarSeriesLabel::BarLabelPosition m_position;
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTBARSERIESPRIVATE_H
