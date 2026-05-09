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
#ifndef QTN_CHARTVIEW_H
#define QTN_CHARTVIEW_H

#include <QBrush>

#include "QtnChart.h"

QTITAN_BEGIN_NAMESPACE

class GraphicsItem;
class ChartTitle;
class ChartViewPrivate;
class ChartSeries;

class QTITAN_EXPORT ChartView : public QObject
{
    Q_OBJECT
public:
    virtual ~ChartView();
public:
    Chart* chart() const;
    bool appendSeries(ChartSeries* series);
    void removeSeries(ChartSeries* series);
    void clearSeries();

    const SeriesList& series() const;
    const QList<ChartTitle*>& titles() const;

    const QBrush& backgroundBrush() const;
    void setBackgroundBrush(const QBrush& brush);

    const QColor& backgroundColor() const;
    void setBackgroundColor(const QColor& color);

    const QColor& borderColor() const;
    void setBorderColor(const QColor& color);
protected:
    ChartView(ChartViewPrivate& d, QObject* parent);
protected:
    QTN_DECLARE_PRIVATE(ChartView)
private:
    Q_DISABLE_COPY(ChartView)
};
typedef ChartView ChartDiagram; //Deprecated

QTITAN_END_NAMESPACE

#endif // QTN_CHARTVIEW_H

