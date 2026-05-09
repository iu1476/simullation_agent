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
#ifndef QTN_CHARTFINANCIALSERIES_H
#define QTN_CHARTFINANCIALSERIES_H

#include "QtitanDef.h"
#include "QtnChartSeries2D.h"

QTITAN_BEGIN_NAMESPACE

class ChartOpenHighLowCloseSeriesPrivate;
/* ChartPointSeries */
class QTITAN_EXPORT ChartOpenHighLowCloseSeries : public ChartSeries2D
{
    Q_OBJECT
public:
    ChartOpenHighLowCloseSeries();
    virtual ~ChartOpenHighLowCloseSeries();
public:
    int lineThickness() const;
    void setLineThickness(int lineThickness);
public:
    QColor customUpColor() const;
    QColor customDownColor() const;
    QColor upColor() const;
    QColor downColor() const;
protected:
    explicit ChartOpenHighLowCloseSeries(ChartOpenHighLowCloseSeriesPrivate& d, QObject* parent);
protected:
    QTN_DECLARE_EX_PRIVATE(ChartOpenHighLowCloseSeries)
    Q_DISABLE_COPY(ChartOpenHighLowCloseSeries)
};

class ChartCandleStickSeriesPrivate;
/* ChartCandleStickSeries */
class QTITAN_EXPORT ChartCandleStickSeries : public ChartOpenHighLowCloseSeries
{
    Q_OBJECT
public:
    ChartCandleStickSeries();
    virtual ~ChartCandleStickSeries();
protected:
    QTN_DECLARE_EX_PRIVATE(ChartCandleStickSeries)
    Q_DISABLE_COPY(ChartCandleStickSeries)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTFINANCIALSERIES_H
