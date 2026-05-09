/****************************************************************************
**
** Qtitan Library by Developer Machines (Charts for Qt.C++)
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
#ifndef QTN_CHARTSERIES2DPRIVATE_H
#define QTN_CHARTSERIES2DPRIVATE_H

#include <QModelIndex>

#include "QtnChartSeries2D.h"
#include "QtnChartSeriesPrivate.h"


QTITAN_BEGIN_NAMESPACE

/* Chart2DModelControllerPrivate */   
class Chart2DModelControllerPrivate : public ChartModelControllerPrivate
{
    Q_OBJECT
public:
    explicit Chart2DModelControllerPrivate();
    virtual ~Chart2DModelControllerPrivate();
protected:
    qreal valueModelByIndex(const QModelIndex& index);
    ChartSeries2D* downCastSeries() const;
protected:
    virtual void reloadData();
    virtual void insertPoint(int i, const QModelIndex& xIndex, const QModelIndex& yIndex);
    virtual void modelChanged(QModelIndex topLeft, QModelIndex bottomRight);
private:
    Q_DISABLE_COPY(Chart2DModelControllerPrivate)
};

class ChartDataTablePrivate;
/* ChartPrivate */   
class ChartSeries2DPrivate : public ChartSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartSeries2D)
public:
    explicit ChartSeries2DPrivate();
    virtual ~ChartSeries2DPrivate();
    virtual ChartView* createView(QObject* parent);
    virtual bool isViewSeries(ChartView* view) const;
public:
    void init();
public:
    bool m_secondaryAxisX;
    bool m_secondaryAxisY;
    ChartDataTablePrivate* m_data;
    ChartSeries2D::ScaleType m_xScaleType;
    ChartSeries2D::ScaleType m_yScaleType;
private:
    Q_DISABLE_COPY(ChartSeries2DPrivate)
};

class ChartAxisItem;
/* Chart2DViewSeriesItem */
class Chart2DViewSeriesItem : public ChartSeriesItem
{
protected:
    explicit Chart2DViewSeriesItem(ChartDataTablePrivate* series, ChartViewItem* areaItem, bool sortPoints = false);
public:
    ChartAxisItem* axisItemX() const;
    ChartAxisItem* axisItemY() const;
    QPointF screenPoint(qreal x, qreal y) const;
public:
    virtual void afterUpdateRange();
    virtual void beforeUpdateRange();
protected:
    ChartAxisItem* m_axisItemX;
    ChartAxisItem* m_axisItemY;
    bool m_sortPoints;
private:
    Q_DISABLE_COPY(Chart2DViewSeriesItem)
    friend class Chart2DViewItem;
    friend class ChartViewFormItem;
};
    
/* Chart2DViewSeriesLabelItem */
class Chart2DViewSeriesLabelItem : public ChartSeriesLabelItem
{
public:
    explicit Chart2DViewSeriesLabelItem(ChartSeriesLabel* label, ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
    virtual ~Chart2DViewSeriesLabelItem();
public:
    virtual void paint(QPainter* p);
public:
    void paint(QPainter* p, const QPointF& centerPoint);
    void paint(QPainter* p, const QPointF& centerPoint, const QString& text);
    void paint(QPainter* p, const QPointF& locationPoint, qreal locationAngle, const QString& text);

    virtual QPointF locationPoint() const;
    virtual qreal locationAngle() const;
    virtual QSizeF locationSize() const;

    virtual void calculateLayout();
    virtual SmartLabelParams* smartLabel();
    void calculateLayout(QPointF centerPoint);

    void calculateLayout(const QPointF& locationPoint, qreal locationAngle, const QString& text);
    void calculateLayout(QPointF centerPoint, const QString& text);
protected:
    QRect formRect() const;
protected:
    SmartLabelParams m_smartLabelParams;
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTSERIES2DPRIVATE_H
