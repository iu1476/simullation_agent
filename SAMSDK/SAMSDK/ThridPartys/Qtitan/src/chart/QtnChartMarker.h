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
#ifndef QTN_CHARTMARKER_H
#define QTN_CHARTMARKER_H

#include <QColor>

#include "QtnChartDef.h"

QTITAN_BEGIN_NAMESPACE
class ChartSeries;
class ChartFillDrawHelper;

class QTITAN_EXPORT ChartMarker : public QObject
{
public:
    enum Type
    {
        Circle,
        Square,
        Diamond,
        Triangle,
        Pentagon,
        Hexagon,
        Star
    };

    explicit ChartMarker(ChartSeries* series);
    virtual ~ChartMarker();

public:
    int size() const;
    void setSize(int size);

    void setBorderVisible(bool borderVisible);
    bool borderVisible() const;

    ChartMarker::Type type() const;
    void setType(ChartMarker::Type type);

    ChartFillDrawHelper* fillHelper() const;

    bool isVisible() const;
    void setVisible(bool visible);

public:
    void paint(QPainter* p, const QPointF& point, const QColor& color, const QColor& color2, const QColor& colorBorder);
    void paint(QPainter* p, const QPointF& point, int width, const QColor& color, const QColor& color2, const QColor& colorBorder);

protected:
    ChartSeries* m_series;
    bool m_borderVisible;
    QColor m_borderColor;
    QColor m_color;
    ChartMarker::Type m_type;
    int m_size;
    bool m_visible;
    ChartFillDrawHelper* m_fillHelper;
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTMARKER_H
