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
#ifndef QTN_CHARTLEGEND_H
#define QTN_CHARTLEGEND_H

#include <QFont>
#include <QBrush>

#include "QtitanDef.h"
#include "QtnChartObject.h"

QTITAN_BEGIN_NAMESPACE

class ChartBorder;

class ChartLegendInterface
{
public:
    virtual const QString& legendName() const = 0;
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect) = 0;
};


class ChartLegendPrivate;

class QTITAN_EXPORT ChartLegend : public ChartObject
{
    Q_OBJECT
    Q_PROPERTY(bool visible READ isVisible WRITE setVisible NOTIFY visibleChanged)
    Q_PROPERTY(QFont font READ font WRITE setFont NOTIFY fontChanged)
public:
    enum LegendDirection
    {
        LegendTopToBottom,
        LegendLeftToRight,
    };

    enum LegendAlignment
    {
        LegendNearOutside,
        LegendNear,
        LegendCenter,
        LegendFar,
        LegendFarOutside,
    };

public:
    explicit ChartLegend(QObject* parent);
    virtual ~ChartLegend();
public:
    bool isVisible() const;
    void setVisible(bool visible);

    const QFont& font() const;
    void setFont(const QFont& font);

    bool isMarkerVisible() const;
    void setMarkerVisible(bool visible);

    const QSize& markerSize() const;
    void setMarkerSize(const QSize& size);

    void setTextColor(const QColor& color);
    const QColor& textColor() const;

    void setBorderColor(const QColor& color);
    const QColor& borderColor() const;
    
    int borderRounded() const;

    void setAntialiasing(bool antialiasing);
    bool antialiasing() const;

    void setHorizontalAlignment(LegendAlignment alignment);
    LegendAlignment horizontalAlignment() const;

    void setVerticalAlignment(LegendAlignment alignment);
    LegendAlignment verticalAlignment() const;

    void setDirection(LegendDirection direction);
    LegendDirection direction() const;

    void setColumnCount(int columnCount);
    int columnCount() const;
Q_SIGNALS:
    void fontChanged(QFont font);
    void visibleChanged(bool visible);
private:
    ChartBorder* border() const;
private:
    friend class Chart;
    friend class ChartLegendItem;
    friend class Chart2DItem;
    Q_DISABLE_COPY(ChartLegend)
    QTN_DECLARE_PRIVATE(ChartLegend)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTLEGEND_H
