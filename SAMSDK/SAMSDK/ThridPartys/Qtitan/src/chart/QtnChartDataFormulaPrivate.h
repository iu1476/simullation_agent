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
#ifndef QTN_CHARTDATAFORMULAPRIVATE_H
#define QTN_CHARTDATAFORMULAPRIVATE_H

#include <QObject>
#include <QVariant>
#include <QVector>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class ChartDataFormulaPrivate
{
public:
    QTN_DECLARE_PUBLIC(ChartDataFormula)
public:
    explicit ChartDataFormulaPrivate();
    virtual ~ChartDataFormulaPrivate();
public:
    void init();
public:
    static qreal calcEMA(qreal currValue, qreal prevValue, qreal emaKoef);
    static qreal calcEMAOnArray(qreal* input, int nOrder, qreal emaKoef = -1.0);
    static qreal calcSMAOnArray(qreal* input, int nPeriod);
public:
    ChartSeries*         m_parentSeries;
    QList<ChartSeries*>  m_arInputSeries;
    QVariant                m_data;
};

/* ChartTrendDataFormulaPrivate */   
class ChartTrendDataFormulaPrivate : public ChartDataFormulaPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartTrendDataFormula)
public:
    explicit ChartTrendDataFormulaPrivate();
    virtual ~ChartTrendDataFormulaPrivate();
    void init();
public:
    void calcTrendCoefficients();
    void calcLinear();
    void calcLogarithmic();
    void calcExponential();
    void calcPower();
    void calcPolynomial();
    QVariant calcYValue(qreal valX);
public:
    ChartTrendDataFormula::TrendType m_type;
    QVector<QPointF> m_arScreenPoints; // trend line screen points
    QVector<qreal> m_arCoef; // trend line coefficients 
    qreal m_minRange;
    qreal m_maxRange;
    int m_polynomialTrendOrder;
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTDATAFORMULAPRIVATE_H
