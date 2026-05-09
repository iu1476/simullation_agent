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
#ifndef QTN_CHARTFINANCIALSERIESPRIVATE_H
#define QTN_CHARTFINANCIALSERIESPRIVATE_H

#include "QtnChartFinancialSeries.h"
#include "QtnChartPointSeriesPrivate.h"
#include "QtnChartSeries2DPrivate.h"

QTITAN_BEGIN_NAMESPACE

enum ValueIndex
{
    chartLow,
    chartHigh,
    chartOpen,
    chartClose
};

/* ChartPointSeriesPrivate */
class ChartOpenHighLowCloseSeriesPrivate : public ChartSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartOpenHighLowCloseSeries)
public:
    explicit ChartOpenHighLowCloseSeriesPrivate();
    virtual ~ChartOpenHighLowCloseSeriesPrivate();
public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
public:
    int m_lineThickness;
    QColor m_clrDownColor;
    QColor m_clrUpColor;
private:
    Q_DISABLE_COPY(ChartOpenHighLowCloseSeriesPrivate)
};

class GraphicsItem;
/* ChartHighLowSeriesItem */
class ChartHighLowSeriesItem : public Chart2DViewSeriesItem
{
public:
    ChartHighLowSeriesItem(ChartDataTablePrivate* series, ChartViewItem* viewItem);
protected:
    ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
public:
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
private:
    Q_DISABLE_COPY(ChartHighLowSeriesItem)
};

/* ChartHighLowSeriesPointItem */
class ChartHighLowSeriesPointItem : public ChartSeriesPointItem
{
public:
    ChartHighLowSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
public:
    virtual void paint(QPainter* p);
public:
    QPointF screenPoint(int index);
};

/* ChartPointSeriesPrivate */
class ChartCandleStickSeriesPrivate : public ChartOpenHighLowCloseSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartCandleStickSeries)
public:
    explicit ChartCandleStickSeriesPrivate();
    virtual ~ChartCandleStickSeriesPrivate();
public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);
private:
    Q_DISABLE_COPY(ChartCandleStickSeriesPrivate)
};

/* ChartCandleStickSeriesItem */
class ChartCandleStickSeriesItem : public Chart2DViewSeriesItem
{
public:
    ChartCandleStickSeriesItem(ChartDataTablePrivate* series, ChartViewItem* viewItem);
protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
};

/* ChartCandleStickSeriesPointItem */
class ChartCandleStickSeriesPointItem : public ChartSeriesPointItem
{
public:
    ChartCandleStickSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
public:
    virtual void paint(QPainter* p);
public:
    QPointF screenPoint(int index);
};


QTITAN_END_NAMESPACE


#endif // QTN_CHARTFINANCIALSERIESPRIVATE_H
