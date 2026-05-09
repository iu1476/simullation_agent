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
#ifndef QTN_CHARTPYRAMIDSERIES_H
#define QTN_CHARTPYRAMIDSERIES_H

#include "QtnChartView.h"
#include "QtnChartSeries.h"

QTITAN_BEGIN_NAMESPACE

class ChartPyramidView2DPrivate;
class QTITAN_EXPORT ChartPyramidView2D : public ChartView
{
    Q_OBJECT
public:
    explicit ChartPyramidView2D(QObject* parent = Q_NULL);
    virtual ~ChartPyramidView2D();
private:
    Q_DISABLE_COPY(ChartPyramidView2D)
    QTN_DECLARE_EX_PRIVATE(ChartPyramidView2D)
};

class ChartPyramidView3DPrivate;
class QTITAN_EXPORT ChartPyramidView3D : public ChartView
{
    Q_OBJECT
public:
    explicit ChartPyramidView3D(QObject* parent = Q_NULL);
    virtual ~ChartPyramidView3D();
private:
    Q_DISABLE_COPY(ChartPyramidView3D)
    QTN_DECLARE_EX_PRIVATE(ChartPyramidView3D)
};

class ChartPyramidSeriesLabel;
class ChartDataTablePrivate;
class ChartPyramidSeriesPrivate;
class QTITAN_EXPORT ChartPyramidSeries : public ChartSeries
{
    Q_OBJECT
    Q_PROPERTY(int transparency READ transparency WRITE setTransparency)
    Q_PROPERTY(int gapSize READ gapSize WRITE setGapSize)
public:
    virtual ~ChartPyramidSeries();
public:
    ChartPyramidSeriesLabel* label() const;

    ChartDataPoint* add(qreal value, const QString& label);
    int count() const;

    int transparency() const;
    void setTransparency(int transparency);

    int gapSize() const;
    void setGapSize(int gapSize);
protected:
    ChartPyramidSeries(ChartPyramidSeriesPrivate& d, QObject* parent);
private:
    ChartDataTablePrivate* data() const;
protected:
    friend class ChartPyramidSeriesItem;
    friend class ChartPyramidSeriesPartItem;
    QTN_DECLARE_EX_PRIVATE(ChartPyramidSeries)
    Q_DISABLE_COPY(ChartPyramidSeries)
};

class ChartPyramidSeries2DPrivate;
/* ChartPyramidSeries2D */
class QTITAN_EXPORT ChartPyramidSeries2D : public ChartPyramidSeries
{
    Q_OBJECT
public:
    explicit ChartPyramidSeries2D();
    virtual ~ChartPyramidSeries2D();
protected:
    QTN_DECLARE_EX_PRIVATE(ChartPyramidSeries2D)
    Q_DISABLE_COPY(ChartPyramidSeries2D)
};

class ChartPyramidSeries3DPrivate;
/* ChartPyramidSeries3D */
class QTITAN_EXPORT ChartPyramidSeries3D : public ChartPyramidSeries
{
    Q_OBJECT
    Q_PROPERTY(bool isCircular READ isCircular WRITE setCircular)
    Q_PROPERTY(int depthPercent READ depthPercent WRITE setDepthPercent)
    Q_PROPERTY(qreal rotation READ rotation WRITE setRotation)
public:
    explicit ChartPyramidSeries3D();
    virtual ~ChartPyramidSeries3D();
public:
    void setCircular(bool circular = false);
    bool isCircular() const;

    void setRotation(qreal angle);
    qreal rotation() const;

    void setDepthPercent(int depthPercent = 20);
    int depthPercent() const;
protected:
    QTN_DECLARE_EX_PRIVATE(ChartPyramidSeries3D)
    Q_DISABLE_COPY(ChartPyramidSeries3D)
};


class ChartPyramidSeriesLabelPrivate;
/* ChartPyramidSeriesLabel */
class QTITAN_EXPORT ChartPyramidSeriesLabel : public ChartSeriesLabel
{
    Q_OBJECT
    Q_PROPERTY(Position position READ position WRITE setPosition)
public:
    enum Position
    {
        Left,
        Right,
        Center
    };
    explicit ChartPyramidSeriesLabel();
    virtual ~ChartPyramidSeriesLabel();
public:
    ChartPyramidSeriesLabel::Position position() const;
    void setPosition(ChartPyramidSeriesLabel::Position pos);
public:
    bool isInside() const;
protected:
    ChartPyramidSeriesLabel(ChartPyramidSeriesLabelPrivate& d, QObject* parent);
private:
    friend class ChartFunnelSeriesPrivate;
    QTN_DECLARE_EX_PRIVATE(ChartPyramidSeriesLabel)
    Q_DISABLE_COPY(ChartPyramidSeriesLabel)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPYRAMIDSERIES_H
