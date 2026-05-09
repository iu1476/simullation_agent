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
#ifndef QTN_CHARTDATAFORMULA_H
#define QTN_CHARTDATAFORMULA_H

#include <QObject>
#include <QVariant>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class ChartSeries;
class ChartDataFormulaPrivate;
/* ChartDataFormula */
class QTITAN_EXPORT ChartDataFormula : public QObject
{
    Q_OBJECT
public:
    virtual ~ChartDataFormula();

public:
    virtual void buildPoints() = 0;
    virtual bool isNonDiscreteCurve() const;

public:
    void setParentSeries(ChartSeries* series);
    ChartSeries* parentSeries() const;
    QVariant data() const;
    void setData(const QVariant& data);

public:
    virtual int inputSeriesCount() const;
    virtual ChartSeries* inputSeriesAt(int nIdx) const;
    virtual int findInputSeriesIndex(ChartSeries* series) const;

protected:
    explicit ChartDataFormula(ChartDataFormulaPrivate& d, QObject* parent = Q_NULL);

protected:
    QTN_DECLARE_PRIVATE(ChartDataFormula)

private:
    Q_DISABLE_COPY(ChartDataFormula)
};

class ChartTrendDataFormulaPrivate;
/* ChartTrendDataFormula */
class QTITAN_EXPORT ChartTrendDataFormula : public ChartDataFormula
{
    Q_OBJECT
public:
    enum TrendType
    {
        Undefined = -1,
        Linear,
        Exponential,
        Logarithmic,
        Polynomial,
        Power
    };

public:
    explicit ChartTrendDataFormula(TrendType type, ChartSeries* series = Q_NULL, const QVariant& data = QVariant());
    virtual ~ChartTrendDataFormula();

public:
    // Operations
    void setEntrySeries(ChartSeries* series);

    void setTrendType(TrendType type, const QVariant& data = QVariant());
    TrendType trendType() const;

    void setCoefficients(const QVector<qreal>& arCoef);
    void appendCoefficient(qreal dblCoef);
    void clearCoefficients();
    const QVector<qreal>& coefficients() const;
    virtual QString formulaToString() const;

    void setTrendRange(qreal minVal, qreal maxVal);
    void trendRange(qreal& minVal, qreal& maxVal) const;

    void setPolynomialTrendOrder(int nOrder);
    int polynomialTrendOrder() const;

    const QVector<QPointF>& screenPoints() const;

public:
    virtual void buildPoints();
    virtual bool isNonDiscreteCurve() const;

protected:
    virtual bool calcYValue(qreal valX, QVariant& valY);

private:
    QTN_DECLARE_EX_PRIVATE(ChartTrendDataFormula)
    Q_DISABLE_COPY(ChartTrendDataFormula)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTDATAFORMULA_H
