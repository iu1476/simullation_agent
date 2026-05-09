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
#ifndef QTN_CHARTSERIES2D_H
#define QTN_CHARTSERIES2D_H

#include "QtnChartSeries.h"
#include "QtnChartView.h"
#include "QtnChartDataPoint.h"
#include "QtnChartMarker.h"

QTITAN_BEGIN_NAMESPACE

class ChartSeries2DPrivate;
/* ChartSeries2D */
class QTITAN_EXPORT ChartSeries2D : public ChartSeries
{
    Q_OBJECT
protected:
    explicit ChartSeries2D(ChartSeries2DPrivate& d, QObject* parent);
public:
    virtual ~ChartSeries2D();
public:
    //Enumeration defines the various scale types that can be used in the chart.
    enum ScaleType
    {
        ScaleQualitative, // Qualitative
        ScaleNumerical,   // Numeric
        ScaleDateTime     // Date time
    };
    ChartDataPoint* addAxisPointY(qreal value, const QString& axisLabel = QString());
    ChartDataPoint* addY(qreal value, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addY(const QVariant& value, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXY(qreal xvalue, qreal yvalue, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXY(const QPointF& value, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXYY1(qreal xvalue, qreal yvalue, qreal yvalue1, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXYY1Y2Y3(const QString& argX, qreal yvalue, qreal yvalue1, qreal yvalue2, qreal yvalue3, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXY(const QVariant& xvalue, const QVariant& yvalue, const QString& label = QString(), const QColor& color = QColor());

    const QVector<ChartDataPoint>& addXY(const QVector<QPointF>& values, const QVector<QString>& labels = QVector<QString>(), const QVector<QColor>& colors = QVector<QColor>());
    const QVector<ChartDataPoint>& addXY(const QVector<qreal>& xvalues, const QVector<qreal>& yvalues, const QVector<QString>& labels = QVector<QString>(), const QVector<QColor>& colors = QVector<QColor>());
public:
    void remove(int index);
    void removeRange(int index, int n);

    int count() const;
    void reserve(int size);
    ChartDataPoint* at(int index) const;
    void clear();

    void setXScaleType(ScaleType scaleType);
    ScaleType xScaleType() const;

    void setYScaleType(ScaleType scaleType);
    ScaleType yScaleType() const;

    void setName(const QString& name);
    const QString& name() const;

    void setLegendText(const QString& legendText);
    const QString& legendText() const;

    void setPointLegendFormat(const QString& strFormat);
    const QString& pointLegendFormat() const;

    void setSecondaryAxisX(bool secondaryAxis);
    bool isSecondaryAxisX() const;

    void setSecondaryAxisY(bool secondaryAxis);
    bool isSecondaryAxisY() const;
private:
    virtual ChartDataTablePrivate* data() const;
private:
    friend class ChartTrendDataFormula;
    friend class ChartTrendDataFormulaPrivate;
    friend class Chart2DModelControllerPrivate;
    friend class ChartBarModelControllerPrivate;
    Q_DISABLE_COPY(ChartSeries2D)
    QTN_DECLARE_EX_PRIVATE(ChartSeries2D)
};

QTITAN_END_NAMESPACE


#endif // QTN_CHARTSERIES2D_H
