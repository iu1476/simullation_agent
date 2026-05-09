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
#ifndef QTN_CHARTDATAPOINT_H
#define QTN_CHARTDATAPOINT_H

#include <QColor>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class ChartSeries;
class ChartDataTablePrivate;
class ChartDataPointPrivate;

/* ChartDataPoint */
class QTITAN_EXPORT ChartDataPoint
{
public:
    ChartDataPoint();
    ChartDataPoint(qreal xvalue, qreal yvalue, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint(qreal xvalue, qreal yvalue, qreal yvalue1, const QString& label = QString(), const QColor& color = QColor());
    ChartDataPoint(const QString& argX, qreal yvalue, qreal yvalue1, qreal yvalue2, qreal yvalue3, const QString& label = QString(), const QColor& color = QColor());
    virtual ~ChartDataPoint();
    void init();

public:
    qreal valueX() const;
    void setValueX(qreal value);

    qreal valueY() const;
    void setValueY(qreal value);

    qreal valueY1() const;
    void setValueY1(qreal value);

    qreal valueY2() const;
    void setValueY2(qreal value);

    qreal valueY3() const;
    void setValueY3(qreal value);

    const QColor& color() const;
    void setColor(const QColor& clr);

    void setLegendText(const QString& legendText);
    const QString& legendText() const;

    void setTooltip(const QString& tooltip);
    const QString& tooltip() const;

    void setLabel(const QString& label);
    const QString& label() const;

    void setAxisLabelX(const QString& axisLabel);
    const QString& axisLabelX() const;

    void setAxisLabelY(const QString& axisLabel);
    const QString& axisLabelY() const;

    int index() const { return m_index; }
    bool special() const { return m_special; }

    int numValue() const { return m_numValue; }
    
    ChartSeries* series() const;
protected:
    ChartDataTablePrivate* m_parent;
    QString m_strArgX;
    qreal m_valueX;
    qreal m_valueY_1;
    qreal m_valueY_2;
    qreal m_valueY_3;
    qreal m_valueY_4;
    int m_numValue;
    int m_palIndex;
    int m_index;
    bool m_special;

    QString m_legentText;
    QString m_tooltipText;
    QString m_labelText;
    QColor m_colorPoint;

protected:
    friend class ChartDataTablePrivate;
    friend class ChartSeriesLabel;
    friend class ChartSeriesPointItem;
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTDATAPOINT_H
