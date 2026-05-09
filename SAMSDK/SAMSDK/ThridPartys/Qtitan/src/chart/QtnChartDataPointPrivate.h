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
#ifndef QTN_CHARTDATAPOINTPRIVATE_H
#define QTN_CHARTDATAPOINTPRIVATE_H

#include <QMap>
#include <QVector>

#include "QtnChartDataPoint.h"

QTITAN_BEGIN_NAMESPACE

class ChartView;
class ChartSeries;
/* ChartDataTablePrivate */
class ChartDataTablePrivate : public QObject
{
    Q_OBJECT
public:
    explicit ChartDataTablePrivate(QObject* parent = Q_NULL);
    virtual ~ChartDataTablePrivate();
public:
    ChartDataPoint* addAxisPointY(qreal value, const QString& axisLabel = QString());
    ChartDataPoint* addY(qreal value, bool special = false, const QString& label= QString(), const QColor& color = QColor());
    ChartDataPoint* addXY(qreal xvalue, qreal yvalue, const QString& label= QString(), const QColor& color = QColor());
    ChartDataPoint* addXY(const QPointF& value, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXYY1(qreal xvalue, qreal yvalue, qreal yvalue1, const QString& label= QString(), const QColor& color = QColor());
    ChartDataPoint* addXYY1(qreal xvalue, qreal yvalue, qreal yvalue1, bool special = false, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXYY1Y2Y3(const QString& argX, qreal yvalue, qreal yvalue1, qreal yvalue2, qreal yvalue3, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addY(const QVariant& value, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint* addXY(const QVariant& xvalue, const QVariant& yvalue, const QString& label = QString(), const QColor& color = QColor());

    const QVector<ChartDataPoint>& addXY(const QVector<QPointF>& values, const QVector<QString>& labels = QVector<QString>(), const QVector<QColor>& colors = QVector<QColor>());
    const QVector<ChartDataPoint>& addXY(const QVector<qreal>& xvalues, const QVector<qreal>& yvalues, const QVector<QString>& labels = QVector<QString>(), const QVector<QColor>& colors = QVector<QColor>());

    const QVector<ChartDataPoint>& data() const;

    void insert(int i, const ChartDataPoint& point);
    void remove(int index);
    void removeRange(int index, int n);

    int count() const;
    void reserve(int size);
    void append(ChartDataPoint* data);
    ChartDataPoint* at(int index) const;
    void clear();

    ChartSeries* series() const;
    ChartSeries* setSeries(ChartSeries* impl);

    void setPaletteIndex(int index);
    int paletteIndex() const;

    void setName(const QString& name);
    const QString& name() const;

    void setLegendText(const QString& legendText);
    const QString& legendText() const;

    void setPointLegendFormat(const QString& strFormat);
    const QString& pointLegendFormat() const;

    void setPointPaletteIndex(int indexPnt, int indexPal);
protected:
    ChartSeries* m_series;
    QVector<ChartDataPoint> m_data;
    
    QString m_strName;
    QString m_strLegendText;
    QString m_strPointLegendFormat;
    int m_palIndex;
protected:
    friend class Chart;
    friend class ChartPrivate;
    Q_DISABLE_COPY(ChartDataTablePrivate)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTDATAPOINTPRIVATE_H
