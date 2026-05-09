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
#ifndef QTN_CHARTVIEW2D_H
#define QTN_CHARTVIEW2D_H

#include "QtnChartView.h"

QTITAN_BEGIN_NAMESPACE

class ChartAxis;
class ChartViewItem;
class ChartViewForm;
class ChartAreas2DTheme;
class ChartView2DPrivate;

class QTITAN_EXPORT ChartView2D : public ChartView
{
    Q_OBJECT
public:
    explicit ChartView2D(QObject* parent = Q_NULL);
    virtual ~ChartView2D();
public:
    bool isRotated() const;
    void setRotated(bool rotated);

    bool isZoomEnabled() const;
    void setZoomEnabled(bool enabled);

    bool isScrollBarEnabled() const;
    void setScrollBarEnabled(bool enabled);
public:
    ChartAxis* axisX() const;
    ChartAxis* axisY() const;
    ChartAxis* secondaryAxisX() const;
    ChartAxis* secondaryAxisY() const;
    ChartAxis* axis(uint axisID) const;
    QRect boundingRect() const;
protected:
    void updateLayout(ChartViewItem* item, QRect boundingRect);
private:
    friend class Chart2DViewItem;
    Q_DISABLE_COPY(ChartView2D)
    QTN_DECLARE_EX_PRIVATE(ChartView2D)
};
typedef ChartView2D ChartDiagram2D; //Deprecated

QTITAN_END_NAMESPACE

#endif // QTN_CHARTVIEW2D_H
