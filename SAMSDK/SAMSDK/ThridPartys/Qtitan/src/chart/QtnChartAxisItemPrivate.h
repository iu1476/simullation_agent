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
#ifndef QTN_CHARTAXISITEMPRIVATE_H
#define QTN_CHARTAXISITEMPRIVATE_H


#include "QtnGraphicsItem.h"

QTITAN_BEGIN_NAMESPACE

class ChartAxis;
class ChartSeriesItem;
class ChartAxisViewTickEnumerator;

/* ChartAxisItem */
class ChartAxisItem : public GraphicsItem
{
    Q_OBJECT;
public:
    explicit ChartAxisItem(ChartAxis* axis, GraphicsItem* parentItem);
    virtual ~ChartAxisItem();

public:
    virtual void createItem() = 0;
    virtual void calcSize(const QRect& rectArea, int labelSize = -1) = 0;
    virtual void setBoundingRect(const QRect& boundingRect) = 0;

public:
    ChartAxis* axis() const;
    qreal gridSpacing() const;

    qreal rangeMinValue() const;
    qreal rangeMaxValue() const;

    qreal rangeMinValueItem() const;
    qreal rangeMaxValueItem() const;

    qreal axisRangeMinValue() const;
    qreal axisRangeMaxValue() const;

    qreal valueToAxis(qreal value) const;
    qreal axisToValue(qreal value) const;

    void appendLegendItems();

protected:
    qreal calculateGridSpacing(qreal axisRangeDelta, qreal screenDelta, qreal gridSpacingFactor);

public:
    QVector<ChartSeriesItem*> m_listSeriesItems;
    ChartAxis* m_axis;
    qreal m_gridSpacing;
    
private:
    Q_DISABLE_COPY(ChartAxisItem)
};

/* Chart2DViewAxisItem */
class Chart2DViewAxisItem : public ChartAxisItem
{
    Q_OBJECT
    class ChartAxisViewTick
    {
    public:
        qreal m_value;
        QString m_strLabel;
        QSize m_szBounds;
        QSizeF m_szLabel;
    };

public:
    explicit Chart2DViewAxisItem(ChartAxis* axis, GraphicsItem* parentItem);
    virtual ~Chart2DViewAxisItem();

public:
    QRect bounds() const;

public:
    virtual void paint(QPainter* p);
    virtual bool hitTest(const QPoint& pt, ChartHitInfo* hitInfo, unsigned long hitInfoFlags);

    void drawGridLines(QPainter* p, const QRect& rcPane);
    void drawInterlaced(QPainter* p, const QRect& rcPane);

    void drawTickMarks(QPainter* p);

    void drawLabels(QPainter* p);
    void drawTitle(QPainter* p);
    void drawScrollBar(QPainter* p);

    void drawConstantLines(QPainter* p, const QRect& rcPane, bool behind);
    void drawStrips(QPainter* p, const QRect& rcPane);

    ChartAxisViewTickEnumerator* createTickMarksEnumerator(bool minor);

    virtual void createItem();

    int calcLabelSize();
    virtual void calcSize(const QRect& rectArea, int labelSize = -1);
    virtual void setBoundingRect(const QRect& boundingRect);
    qreal distanceToPoint(qreal x) const;
    qreal scale() const;

    bool isScollBarVisible() const;

    int size() const;
    bool isVertical() const;

public:
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
    virtual void mouseReleaseEvent(QMouseEvent* event);
    virtual void wheelEvent(QWheelEvent* event);
    
    virtual void formDragging(int dx, int dy);

protected:
    void createTickMarks(QRect rectArea);

public:
    QVector<ChartAxisViewTick> m_arrTicks;

protected:
    QRect m_boundingRect;
    int m_size;

    bool m_pressLeftButtom;
    QPoint m_ptOldPosition;
    QRectF m_boundingScrollBar;
    QRectF m_boundingThumb;

private:
    Q_DISABLE_COPY(Chart2DViewAxisItem)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTAXISITEMPRIVATE_H
