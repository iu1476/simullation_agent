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
#ifndef QTN_CHARTPIESERIES_H
#define QTN_CHARTPIESERIES_H

#include "QtnChartView.h"
#include "QtnChartSeries.h"

QTITAN_BEGIN_NAMESPACE

class ChartPieView2DPrivate;
class QTITAN_EXPORT ChartPieView2D : public ChartView
{
    Q_OBJECT
public:
    explicit ChartPieView2D(QObject* parent = Q_NULL);
private:
    Q_DISABLE_COPY(ChartPieView2D)
    QTN_DECLARE_EX_PRIVATE(ChartPieView2D)
};

class ChartPieView3DPrivate;
class QTITAN_EXPORT ChartPieView3D : public ChartView
{
    Q_OBJECT
public:
    explicit ChartPieView3D(QObject* parent = Q_NULL);
private:
    Q_DISABLE_COPY(ChartPieView3D)
    QTN_DECLARE_EX_PRIVATE(ChartPieView3D)
};

class ChartPieSeriesPrivate;
class ChartPieSeriesLabel;

class QTITAN_EXPORT ChartPieSeries : public ChartSeries
{
    Q_OBJECT
    Q_PROPERTY(int rotation READ rotation WRITE setRotation)
    Q_PROPERTY(bool isExploded READ isExploded)
    Q_PROPERTY(int explodeRelativeSizePercent READ explodeRelativeSizePercent WRITE setExplodeRelativeSizePercent)
public:
    virtual ~ChartPieSeries();
public:
    ChartPieSeriesLabel* label() const;

    QColor borderColor() const;

    int rotation() const;
    void setRotation(int rotation);

    int heightPercent() const;
    void setHeightPercent(int heightPercent);

    int explodeRelativeSizePercent() const;
    void setExplodeRelativeSizePercent(int sizePercent);
    bool isExploded() const;

    ChartDataPoint* add(qreal value, bool special = false, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* at(int index) const;
    int count() const;
    void remove(int index);
    void clear();

    QAbstractItemModel* model() const;
    void setModel(QAbstractItemModel* model);

    ChartModelController* modelController();
protected:
    explicit ChartPieSeries(ChartPieSeriesPrivate& d, QObject* parent);
private:
    ChartDataTablePrivate* data() const;
protected:
    friend class ChartPieModelControllerPrivate;
    friend class ChartPieSeriesSliceItem;
    QTN_DECLARE_EX_PRIVATE(ChartPieSeries)
    Q_DISABLE_COPY(ChartPieSeries)
};

class ChartBorder;
class ChartPieSeries2DPrivate;
/* ChartPieSeries2D */
class QTITAN_EXPORT ChartPieSeries2D : public ChartPieSeries
{
    Q_OBJECT
public:
    explicit ChartPieSeries2D();
    virtual ~ChartPieSeries2D();
protected:
    explicit ChartPieSeries2D(ChartPieSeries2DPrivate& d, QObject* parent);
private:
    friend class ChartPieSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartPieSeries2D)
    Q_DISABLE_COPY(ChartPieSeries2D)
};


class ChartDoughnutSeries2DPrivate;
/* ChartDoughnutSeries2D */
class QTITAN_EXPORT ChartDoughnutSeries2D : public ChartPieSeries2D
{
    Q_OBJECT
    Q_PROPERTY(int holePercent READ holePercent WRITE setHolePercent)
public:
    explicit ChartDoughnutSeries2D();
    virtual ~ChartDoughnutSeries2D();
protected:
    explicit ChartDoughnutSeries2D(ChartPieSeries2DPrivate& d, QObject* parent);
public:
    int holePercent() const;
    void setHolePercent(int holePercent);
private:
    friend class ChartPieSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartDoughnutSeries2D)
    Q_DISABLE_COPY(ChartDoughnutSeries2D)
};


class ChartPieSeries3DPrivate;
/* ChartPieSeries3D */
class QTITAN_EXPORT ChartPieSeries3D : public ChartPieSeries2D
{
    Q_OBJECT
    Q_PROPERTY(int aspectAngle READ aspectAngle WRITE setAspectAngle)
public:
    explicit ChartPieSeries3D();
    virtual ~ChartPieSeries3D();
protected:
    explicit ChartPieSeries3D(ChartPieSeries3DPrivate& d, QObject* parent);
public:
    int aspectAngle() const;
    void setAspectAngle(int angle);
private:
    friend class ChartPieSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartPieSeries3D)
    Q_DISABLE_COPY(ChartPieSeries3D)
};


class ChartDoughnutSeries3DPrivate;
/* ChartDoughnutSeries3D */
class QTITAN_EXPORT ChartDoughnutSeries3D : public ChartDoughnutSeries2D
{
    Q_OBJECT
public:
    explicit ChartDoughnutSeries3D();
    virtual ~ChartDoughnutSeries3D();
protected:
    explicit ChartDoughnutSeries3D(ChartDoughnutSeries3DPrivate& d, QObject* parent);
public:
    int aspectAngle() const;
    void setAspectAngle(int angle);
private:
    friend class ChartPieSeriesItem;
    QTN_DECLARE_EX_PRIVATE(ChartDoughnutSeries3D)
    Q_DISABLE_COPY(ChartDoughnutSeries3D)
};


class ChartPieSeriesLabelPrivate;
/* ChartPieSeriesLabel */
class QTITAN_EXPORT ChartPieSeriesLabel : public ChartSeriesLabel
{
    Q_OBJECT
    Q_PROPERTY(ChartPieSeriesLabel::PieLabelPosition position READ position WRITE setPosition)
    Q_PROPERTY(bool isInside READ isInside)
    Q_ENUMS(PieLabelPosition)
public:
    enum PieLabelPosition
    {
        PieLabelOutside,
        PieLabelInside,
        PieLabelRadial,
    };
public:
    explicit ChartPieSeriesLabel(QObject* p = Q_NULL);
    virtual ~ChartPieSeriesLabel();

public:
    PieLabelPosition position() const;
    void setPosition(PieLabelPosition pos);
    bool isInside() const;

private:
    friend class ChartSliceLabelItem;
    Q_DISABLE_COPY(ChartPieSeriesLabel)
    QTN_DECLARE_EX_PRIVATE(ChartPieSeriesLabel)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPIESERIES_H
