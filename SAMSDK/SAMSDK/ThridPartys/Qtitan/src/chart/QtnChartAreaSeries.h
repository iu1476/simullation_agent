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
#ifndef QTN_CHARTAREASERIES_H
#define QTN_CHARTAREASERIES_H

#include "QtnChartPointSeries.h"

QTITAN_BEGIN_NAMESPACE

class ChartFillDrawHelper;
class ChartAreaSeries2DPrivate;
/* ChartAreaSeries2D */
class QTITAN_EXPORT ChartAreaSeries2D : public ChartPointSeries
{
    Q_OBJECT
    Q_PROPERTY(int thickness READ thickness WRITE setThickness)
    Q_PROPERTY(int transparency READ transparency WRITE setTransparency)
public:
    explicit ChartAreaSeries2D();
    virtual ~ChartAreaSeries2D();
protected:
    ChartAreaSeries2D(ChartAreaSeries2DPrivate& d, QObject* parent);
public:
    ChartFillDrawHelper* fillHelper() const;
    ChartBorder* border() const;
public:
    int thickness() const;
    void setThickness(int thickness);

    int transparency() const;
    void setTransparency(int transparency);
private:
    QTN_DECLARE_EX_PRIVATE(ChartAreaSeries2D)
    Q_DISABLE_COPY(ChartAreaSeries2D)
};

/* ChartSplineAreaSeries2D */
class QTITAN_EXPORT ChartSplineAreaSeries2D : public ChartAreaSeries2D
{
    Q_OBJECT
public:
    explicit ChartSplineAreaSeries2D();
    virtual ~ChartSplineAreaSeries2D();
private:
    Q_DISABLE_COPY(ChartSplineAreaSeries2D)
};

class ChartStackedAreaSeries2DPrivate;
/* ChartStackedAreaSeries2D */
class QTITAN_EXPORT ChartStackedAreaSeries2D : public ChartAreaSeries2D
{
    Q_OBJECT
public:
    explicit ChartStackedAreaSeries2D();
    virtual ~ChartStackedAreaSeries2D();
public:
    void setStackHeight(qreal level = 100.0);
    qreal stackHeight() const;
private:
    QTN_DECLARE_EX_PRIVATE(ChartStackedAreaSeries2D)
    Q_DISABLE_COPY(ChartStackedAreaSeries2D)
};

/* ChartStackedSplineAreaSeries2D */
class QTITAN_EXPORT ChartStackedSplineAreaSeries2D : public ChartStackedAreaSeries2D
{
    Q_OBJECT
public:
    explicit ChartStackedSplineAreaSeries2D();
    virtual ~ChartStackedSplineAreaSeries2D();
private:
    Q_DISABLE_COPY(ChartStackedSplineAreaSeries2D)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTAREASERIES_H
