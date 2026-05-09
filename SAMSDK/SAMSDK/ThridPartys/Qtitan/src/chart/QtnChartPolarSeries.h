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
#ifndef QTN_CHARTPOLARSERIES_H
#define QTN_CHARTPOLARSERIES_H

#include "QtnChartPointSeries.h"
#include "QtnChartPolarSeries.h"

QTITAN_BEGIN_NAMESPACE

class ChartViewItem;
class ChartPolarPointSeriesLabel;
class ChartPolarView2DPrivate;

class QTITAN_EXPORT ChartPolarView2D : public ChartView
{
    Q_OBJECT
public:
    enum Type
    {
        Circle,
        Polygon
    };
    explicit ChartPolarView2D(QObject* parent);
    virtual ~ChartPolarView2D();
public:
    ChartAxis* axisX() const;
    ChartAxis* axisY() const;

    void setType(Type type);
    Type type() const;

    int startAngle() const;
    void setStartAngle(int angle);

protected:
    void updateLayout(ChartViewItem* item, QRect rcBounds);

private:
    friend class ChartPolarViewItem;
    Q_DISABLE_COPY(ChartPolarView2D)
    QTN_DECLARE_EX_PRIVATE(ChartPolarView2D)
};


class ChartPolarPointSeries2DPrivate;
class QTITAN_EXPORT ChartPolarPointSeries2D : public ChartSeries2D
{
    Q_OBJECT
public:
    ChartPolarPointSeries2D();
    virtual ~ChartPolarPointSeries2D();

    ChartPolarPointSeriesLabel* label() const;

    int markerSize() const;
    void setMarkerSize(int size);

    void setMarkerBorderVisible(bool borderVisible);
    bool markerBorderVisible() const;

    ChartMarker::Type markerType() const;
    void setMarkerType(ChartMarker::Type type);

    bool isMarkerVisible() const;
    void setMarkerVisible(bool visible);

protected:
    explicit ChartPolarPointSeries2D(ChartPolarPointSeries2DPrivate& d);
protected:
    friend class ChartPolarPointSeriesLabelItem;
    friend class ChartPolarPointSeriesPointItem;
    friend class ChartPolarPointSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartPolarPointSeries2D)
    Q_DISABLE_COPY(ChartPolarPointSeries2D)
};

class ChartPolarLineSeries2DPrivate;
class QTITAN_EXPORT ChartPolarLineSeries2D : public ChartPolarPointSeries2D
{
    Q_OBJECT
public:
    ChartPolarLineSeries2D();
    virtual ~ChartPolarLineSeries2D();
protected:
    explicit ChartPolarLineSeries2D(ChartPolarLineSeries2DPrivate& d);
protected:
    friend class ChartPolarLineSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartPolarLineSeries2D)
    Q_DISABLE_COPY(ChartPolarLineSeries2D)
};

class ChartPolarSplineSeries2DPrivate;
class QTITAN_EXPORT ChartPolarSplineSeries2D : public ChartPolarLineSeries2D
{
    Q_OBJECT
public:
    explicit ChartPolarSplineSeries2D();
    virtual ~ChartPolarSplineSeries2D();
    friend class ChartPolarSplineSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartPolarSplineSeries2D)
    Q_DISABLE_COPY(ChartPolarSplineSeries2D)
};

class ChartPolarAreaSeries2DPrivate;
class QTITAN_EXPORT ChartPolarAreaSeries2D : public ChartPolarPointSeries2D
{
    Q_OBJECT
public:
    ChartPolarAreaSeries2D();
    virtual ~ChartPolarAreaSeries2D();

    int transparency() const;
    void setTransparency(int transparency);
protected:
    explicit ChartPolarAreaSeries2D(ChartPolarAreaSeries2DPrivate& d);
protected:
    friend class ChartPolarViewLineSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartPolarAreaSeries2D)
    Q_DISABLE_COPY(ChartPolarAreaSeries2D)
};

class ChartPolarSplineAreaSeries2DPrivate;
/* ChartPolarSplineAreaSeries2D */
class QTITAN_EXPORT ChartPolarSplineAreaSeries2D : public ChartPolarAreaSeries2D
{
    Q_OBJECT
public:
    ChartPolarSplineAreaSeries2D();
    virtual ~ChartPolarSplineAreaSeries2D();
protected:
    friend class ChartPolarSplineAreaSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartPolarSplineAreaSeries2D)
    Q_DISABLE_COPY(ChartPolarSplineAreaSeries2D)
};

class ChartPolarPointSeriesLabelPrivate;

class QTITAN_EXPORT ChartPolarPointSeriesLabel : public ChartPointSeriesLabel
{
    Q_OBJECT
public:
    explicit ChartPolarPointSeriesLabel(QObject* p = Q_NULL);
    virtual ~ChartPolarPointSeriesLabel();
private:
    QTN_DECLARE_EX_PRIVATE(ChartPolarPointSeriesLabel)
        Q_DISABLE_COPY(ChartPolarPointSeriesLabel)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPOLARSERIES_H
