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
#ifndef QTN_CHARTFUNNELSERIES_H
#define QTN_CHARTFUNNELSERIES_H

#include "QtnChartPyramidSeries.h"

QTITAN_BEGIN_NAMESPACE

class ChartFunnelView2DPrivate;
class QTITAN_EXPORT ChartFunnelView2D : public ChartView
{
    Q_OBJECT
public:
    explicit ChartFunnelView2D(QObject* parent = Q_NULL);
    virtual ~ChartFunnelView2D();
private:
    Q_DISABLE_COPY(ChartFunnelView2D)
    QTN_DECLARE_EX_PRIVATE(ChartFunnelView2D)
};

class ChartFunnelView3DPrivate;
class QTITAN_EXPORT ChartFunnelView3D : public ChartView
{
    Q_OBJECT
public:
    explicit ChartFunnelView3D(QObject* parent = Q_NULL);
    virtual ~ChartFunnelView3D();
private:
    Q_DISABLE_COPY(ChartFunnelView3D)
    QTN_DECLARE_EX_PRIVATE(ChartFunnelView3D)
};

class ChartFunnelSeriesPrivate;
class QTITAN_EXPORT ChartFunnelSeries : public ChartPyramidSeries
{
    Q_OBJECT
    Q_PROPERTY(int neckWidth READ neckWidth WRITE setNeckWidth)
public:
    virtual ~ChartFunnelSeries();
public:
    void setNeckHeightInPercents(qreal height);
    void setNeckHeightInValues(qreal value);

    bool isNeckHeightValue() const;
    qreal neckHeight() const;

    void setNeckWidth(int width);
    int neckWidth() const;
protected:
    ChartFunnelSeries(ChartFunnelSeriesPrivate& d, QObject* parent);
private:
    QTN_DECLARE_EX_PRIVATE(ChartFunnelSeries)
    Q_DISABLE_COPY(ChartFunnelSeries)
};

class ChartFunnelSeries2DPrivate;
class QTITAN_EXPORT ChartFunnelSeries2D : public ChartFunnelSeries
{
    Q_OBJECT
public:
    explicit ChartFunnelSeries2D();
    virtual ~ChartFunnelSeries2D();
private:
    QTN_DECLARE_EX_PRIVATE(ChartFunnelSeries2D)
    Q_DISABLE_COPY(ChartFunnelSeries2D)
};

class ChartFunnelSeries3DPrivate;
class QTITAN_EXPORT ChartFunnelSeries3D : public ChartFunnelSeries
{
    Q_OBJECT
public:
    explicit ChartFunnelSeries3D();
    virtual ~ChartFunnelSeries3D();
public:
    void setDepthPercent(int depthPercent = 20);
    int depthPercent() const;
private:
    QTN_DECLARE_EX_PRIVATE(ChartFunnelSeries3D)
    Q_DISABLE_COPY(ChartFunnelSeries3D)
};


QTITAN_END_NAMESPACE

#endif // QTN_CHARTFUNNELSERIES_H
