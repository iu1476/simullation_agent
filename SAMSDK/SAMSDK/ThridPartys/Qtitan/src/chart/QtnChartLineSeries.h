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
#ifndef QTN_CHARTLINESERIES_H
#define QTN_CHARTLINESERIES_H

#include "QtnChartPointSeries.h"

QTITAN_BEGIN_NAMESPACE

class ChartLineSeries2DPrivate;
 /* ChartLineSeries2D */
class QTITAN_EXPORT ChartLineSeries2D : public ChartPointSeries
{
    Q_OBJECT
    Q_PROPERTY(bool thickness READ thickness WRITE setThickness)
public:
    explicit ChartLineSeries2D();
    virtual ~ChartLineSeries2D();
protected:
    ChartLineSeries2D(ChartLineSeries2DPrivate& d, QObject* parent);
public:
    void setThickness(int thickness);
    int thickness() const;
    void setDashStyle(Qt::PenStyle dashStyle);
    Qt::PenStyle dashStyle() const;
private:
    friend class ChartLineSeriesItem;
    friend class ChartSplineSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartLineSeries2D)
    Q_DISABLE_COPY(ChartLineSeries2D)
};

class ChartStepLineSeries2DPrivate;
/* ChartStepLineSeries2D */
class QTITAN_EXPORT ChartStepLineSeries2D : public ChartLineSeries2D
{
    Q_OBJECT
public:
    explicit ChartStepLineSeries2D();
    virtual ~ChartStepLineSeries2D();
public:
    bool invertedStep() const;
    void setInvertedStep(bool invertedStep);
private:
    friend class ChartStepLineSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartStepLineSeries2D)
    Q_DISABLE_COPY(ChartStepLineSeries2D)
};

/* ChartSplineSeries2D */
class QTITAN_EXPORT ChartSplineSeries2D : public ChartLineSeries2D
{
    Q_OBJECT
public:
    explicit ChartSplineSeries2D();
    virtual ~ChartSplineSeries2D();
private:
    Q_DISABLE_COPY(ChartSplineSeries2D)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTLINESERIES_H
