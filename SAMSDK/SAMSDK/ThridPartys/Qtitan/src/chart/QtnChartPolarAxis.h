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
#ifndef QTN_CHARTPOLARAXIS_H
#define QTN_CHARTPOLARAXIS_H

#include "QtnChartAxis.h"
#include "QtnChartPolarAxis.h"

QTITAN_BEGIN_NAMESPACE

class ChartPolarView2D;
class ChartPolarAxisXPrivate;

class QTITAN_EXPORT ChartPolarAxisX : public ChartAxis
{
    Q_OBJECT
public:
    explicit ChartPolarAxisX(ChartPolarView2D* view);
public:
    virtual bool isVertical() const;
    virtual bool isValuesAxis() const;
    virtual qreal calcSideMarginsValue(qreal minValue, qreal maxValue) const;
private:
    Q_DISABLE_COPY(ChartPolarAxisX)
    QTN_DECLARE_EX_PRIVATE(ChartPolarAxisX)
};

class ChartPolarAxisYPrivate;

class QTITAN_EXPORT ChartPolarAxisY : public ChartAxis
{
    Q_OBJECT
public:
    explicit ChartPolarAxisY(ChartPolarView2D* view);

public:
    virtual bool isVertical() const;
    virtual bool isValuesAxis() const;

    virtual qreal calcSideMarginsValue(qreal minValue, qreal maxValue) const;

private:
    Q_DISABLE_COPY(ChartPolarAxisY)
    QTN_DECLARE_EX_PRIVATE(ChartPolarAxisY)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPOLARAXIS_H
