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
#ifndef QTN_CHARTVIEW_PRIVATE_H
#define QTN_CHARTVIEW_PRIVATE_H

#include <QRectF>

#include "QtnChartView.h"
#include "QtnChartView2D.h"
#include "QtnChartPolarSeries.h"
#include "QtnGraphicsItem.h"
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class GraphicsItem;
class ChartViewItem;
class ChartViewForm;
class ChartDataTablePrivate;

/* ChartViewPrivate */
class ChartViewPrivate : public QObject
{
    Q_OBJECT
public:
    QTN_DECLARE_PUBLIC(ChartView)
public:
    explicit ChartViewPrivate();
    virtual ~ChartViewPrivate();
public:
    static inline ChartViewPrivate* _get(ChartView* view)
    { return &view->qtn_d(); }
    static inline const ChartViewPrivate* _get(const ChartView* view)
    { return &view->qtn_d(); }
public:
    void init();
public:
    void createTitleItem(GraphicsItem* parentItem);
    void calculateTitleItem(QRect& rcChart, GraphicsItem* parentItem);
public:
    virtual ChartViewItem* createItem(GraphicsItem* parent);
public:
    QList<ChartTitle*> m_listTitles;
    SeriesList m_seriesList;
    ChartViewForm* m_form;
private:
    Q_DISABLE_COPY(ChartViewPrivate)
};

class ChartViewItem : public GraphicsItem
{
    Q_OBJECT
public:
    explicit ChartViewItem(ChartView* view, GraphicsItem* parentItem);
public:
    QRect boundingRect() const;
    ChartView* view() const;
    GraphicsItem* labelsItem() const;
    GraphicsItem* seriesItem() const;
public:
    virtual int calculateAxisLabelSize();
    virtual void calculateItem(QRect& boundingRect, int labelSize = -1);
    virtual void updateRange();
    virtual void createItem();
    virtual void calculateSeriesLayout();
protected:
    virtual void paint(QPainter* p);
protected:
    void arrangeDataLabels();
protected:
    ChartView* m_view;
    QRect m_boundingRect;
    GraphicsItem* m_labelsItem;
    GraphicsItem* m_seriesItem;
    GraphicsItem* m_titlesItem;
};

class ChartAxis;
class ChartView2DPrivate : public ChartViewPrivate
{
    Q_OBJECT
public:
    QTN_DECLARE_EX_PUBLIC(ChartView2D)
public:
    explicit ChartView2DPrivate();
    virtual ~ChartView2DPrivate();
public:
    void init();
public:
    virtual ChartViewItem* createItem(GraphicsItem* parent);
public:
    QRect m_boundingRect;
    ChartAxis* m_axisX;
    ChartAxis* m_axisY;
    ChartAxis* m_secondaryAxisX;
    ChartAxis* m_secondaryAxisY;
    bool m_rotated       : 1;
    bool m_enabledZoom   : 1;
    bool m_enabledScroll : 1;
private:
    Q_DISABLE_COPY(ChartView2DPrivate)
};

class ChartViewFormItem;
/* Chart2DViewItem */
class Chart2DViewItem : public ChartViewItem
{
    Q_OBJECT
public:
    explicit Chart2DViewItem(ChartView* view, GraphicsItem* parent);
    virtual ~Chart2DViewItem();
public:
    ChartViewFormItem* viewFormItem() const;
public:
    void createItem();
    int calculateAxisLabelSize();
    void calculateItem(QRect& boundingRect, int labelSize = -1);
    void updateRange();
    void addAxisItem(GraphicsItem* parentItem, ChartAxis* axis);
    GraphicsItem* axisItem() const;
public:
    virtual void paint(QPainter* p);
    virtual bool hitTest(const QPoint& pt, ChartHitInfo* hitInfo, unsigned long hitInfoFlags);
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void wheelEvent(QWheelEvent* event);
public:
    void checkLabelBounds(const QRectF& boundingRect);
public:
    GraphicsItem* m_axisItem;
    ChartViewFormItem* m_viewForm;
    QRect m_rcLabelPadding;
};

class ChartFillDrawHelper;

class ChartViewForm : public QObject
{
    Q_OBJECT
public:
    explicit ChartViewForm(ChartView* view);
    virtual ~ChartViewForm();
public:
    virtual GraphicsItem* createItem(GraphicsItem* parent);
public:
    const QBrush& backgroundBrush() const;
    void setBackgroundBrush(const QBrush& brush);

    const QColor& backgroundColor() const;
    void setBackgroundColor(const QColor& color);

    const QColor& borderColor() const;
    void setBorderColor(const QColor& color);

    ChartFillDrawHelper* fillHelper() const;
    ChartFillDrawHelper* currentFillHelper() const;
public:
    ChartAreas2DTheme* theme() const;
    ChartView* view() const;
protected:
    ChartView* m_view;
    QBrush m_backgroundBrush;
    QColor m_backgroundColor;
    QColor m_borderColor;
    ChartFillDrawHelper* m_backgroundFillHelper;
};

class ChartSeriesItem;
class ChartAxisItem;
class ChartAxis;

class ChartViewFormItem : public GraphicsItem
{
    Q_OBJECT
public:
    explicit ChartViewFormItem(ChartViewForm* form, GraphicsItem* parent);
    virtual ~ChartViewFormItem();
public:
    QRect bounds() const;
    QPointF screenPoint(const ChartSeriesItem* item, qreal x, qreal y) const;
    void calculateItem(const QRect& boundingRect);
public:
    ChartAxisItem* axisItem(ChartAxis* axis) const;
    GraphicsItem* createSeriesItem();
protected:
    virtual void paint(QPainter* p);
    virtual void drawGridLines(QPainter* p, ChartAxisItem* axis);
    virtual void drawInterlaced(QPainter* p, ChartAxisItem* axis);
    virtual void drawConstantLines(QPainter* p, ChartAxisItem* axis, bool behind);
    virtual void drawStrips(QPainter* p, ChartAxisItem* axis);
protected:
    bool findScollBarAxis() const;
    void handleCursor(Qt::CursorShape shapeCursor);
public:
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
    virtual void mouseReleaseEvent(QMouseEvent* event);
public:
    ChartViewForm* m_form;
    GraphicsItem* m_seriesItem;
    QRect m_boundingRect;
    QPoint m_ptOldPosition;
    bool m_pressLeftButtom;
};

class ChartPolarView2DPrivate : public ChartViewPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPolarView2D)
public:
    explicit ChartPolarView2DPrivate();
    virtual ~ChartPolarView2DPrivate();
    void init();
public:
    virtual ChartViewItem* createItem(GraphicsItem* parent);
public:
    ChartAxis* m_axisX;
    ChartAxis* m_axisY;
    ChartPolarView2D::Type m_type;
    int m_startAngle;
private:
    Q_DISABLE_COPY(ChartPolarView2DPrivate)
};

class ChartPolarAxisItem;
class ChartPolarAxisXItem;
class ChartPolarAxisYItem;
class ChartLineDrawHelper;
/* ChartPolarViewItem */
class ChartPolarViewItem : public ChartViewItem
{
public:
    explicit ChartPolarViewItem(ChartView* view, GraphicsItem* parent);
public:
    virtual void createItem();
    virtual void calculateItem(QRect& boundingRect, int labelSize = -1);
    virtual void updateRange();
    virtual void calculateSeriesLayout();
public:
    ChartPolarAxisXItem* axisXItem() const;
    ChartPolarAxisYItem* axisYItem() const;
    QPointF screenPoint(const ChartSeriesItem* item, qreal x, qreal y) const;
    void checkLabelBounds(const QRectF& rcBounds);
protected:
    virtual void paint(QPainter* p);
public:
    void paintPolygonLine(QPainter* p, qreal radius, const QColor& color, ChartLineDrawHelper* lineHelper);
protected:
    ChartPolarAxisItem* appendAxisItem(GraphicsItem* parentItem, ChartAxis* axis);
protected:
    GraphicsItem* m_axisItems;
    ChartPolarAxisXItem* m_axisXItem;
    ChartPolarAxisYItem* m_axisYItem;
    QRect  m_rectLabelPadding;
    QPoint m_center;
    int    m_radius;
private:
    Q_DISABLE_COPY(ChartPolarViewItem)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTVIEW_PRIVATE_H

