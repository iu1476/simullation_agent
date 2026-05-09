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
#ifndef QTN_CHARTBARSERIES_H
#define QTN_CHARTBARSERIES_H

#include <QRectF>
#include "QtnChartSeries2D.h"

QTITAN_BEGIN_NAMESPACE

class ChartBarSeriesLabel;
class ChartBarSeries2DPrivate;

class QTITAN_EXPORT ChartBarSeries2D : public ChartSeries2D
{
    Q_OBJECT
public:
    explicit ChartBarSeries2D();
    virtual ~ChartBarSeries2D();
protected:
    ChartBarSeries2D(ChartBarSeries2DPrivate& d, QObject* parent);
public:
    ChartBarSeriesLabel* label() const;
    
    qreal width() const;
    void setWidth(qreal width);

    bool isSideBySide() const;
    void setSideBySide(bool sideBySide);

    int distanceFixed() const;
    void setDistanceFixed(int barDistanceFixed);

    int transparency() const;
    void setTransparency(int transparency);

    QAbstractItemModel* model() const;
    void setModel(QAbstractItemModel* model);

    ChartModelController* modelController();
private:
    friend class ChartBarSeriesItem;
    friend class ChartBarSeriesPointItem;
    Q_DISABLE_COPY(ChartBarSeries2D)
    QTN_DECLARE_EX_PRIVATE(ChartBarSeries2D)
};

class ChartStackedBarSeries2DPrivate;
/* ChartStackedBarSeries2D */
class QTITAN_EXPORT ChartStackedBarSeries2D : public ChartBarSeries2D
{
    Q_OBJECT
public:
    explicit ChartStackedBarSeries2D();
    virtual ~ChartStackedBarSeries2D();
public:
    void setStackHeight(qreal level = 100.0);
    qreal stackHeight() const;

    void setStackGroup(int stackGroup);
    int stackGroup() const;
private:
    Q_DISABLE_COPY(ChartStackedBarSeries2D)
    QTN_DECLARE_EX_PRIVATE(ChartStackedBarSeries2D)
};

class ChartBarSeriesLabelPrivate;
/* ChartBarSeriesLabel */
class QTITAN_EXPORT ChartBarSeriesLabel : public ChartSeriesLabel
{
    Q_OBJECT
    Q_PROPERTY(ChartBarSeriesLabel::BarLabelPosition position READ position WRITE setPosition)
    Q_ENUMS(BarLabelPosition)
public:
    enum BarLabelPosition
    {
        ChartBarLabelTop,
        ChartBarLabelCenter
    };
public:
    explicit ChartBarSeriesLabel(QObject* p = Q_NULL);
    virtual ~ChartBarSeriesLabel();
public:
    void setPosition(BarLabelPosition position);
    BarLabelPosition position() const;
private:
    Q_DISABLE_COPY(ChartBarSeriesLabel)
    QTN_DECLARE_EX_PRIVATE(ChartBarSeriesLabel)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTBARSERIES_H
