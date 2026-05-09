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
#ifndef QTN_CHARTSERIESPRIVATE_H
#define QTN_CHARTSERIESPRIVATE_H

#include <float.h>
#include <QColor>
#include <QModelIndex>

#include "QtnGraphicsItem.h"
#include "QtnChartLegend.h"
#include "QtnChartSeries.h"


QTITAN_BEGIN_NAMESPACE

/* ChartModelControllerPrivate */
class ChartModelControllerPrivate : public QObject
{
    Q_OBJECT
public:
    QTN_DECLARE_PUBLIC(ChartModelController)
public:
    explicit ChartModelControllerPrivate();
    virtual ~ChartModelControllerPrivate();
public:
    int sizeRange() const;
    int beginPos() const;
    QModelIndex modelIndexX(int pos);
    QModelIndex modelIndexY(int pos);
    bool isLabelIndex(const QModelIndex& index) const;
    bool isValueIndex(const QModelIndex& index) const;
protected:
    void insertData(int start, int finish);
    void removeData(int start, int finish);
    virtual void insertPoint(int i, const QModelIndex& xIndex, const QModelIndex& yIndex);
    virtual void modelChanged(QModelIndex topLeft, QModelIndex bottomRight) = 0;
    virtual void reloadData() = 0;
protected:
    void modelDataChanged(QModelIndex parent, int start, int finish, bool rows, bool remove);
protected Q_SLOTS:
    void modelUpdated(QModelIndex topLeft, QModelIndex bottomRight);
    void modelRowsAdded(QModelIndex parent, int start, int finish);
    void modelRowsRemoved(QModelIndex parent, int start, int finish);
    void modelColumnsAdded(QModelIndex parent, int start, int finish);
    void modelColumnsRemoved(QModelIndex parent, int start, int finish);
    void modelDestroyed();
protected:
    QAbstractItemModel* m_model;
    ChartSeries* m_series;
    Qt::Orientation m_orientation;
private:
    int m_axisXColumn;
    int m_axisYColumn;
    int m_columnBegin;
    int m_columnEnd;
    int m_axisXRow;
    int m_axisYRow;
    int m_rowBegin;
    int m_rowEnd;
private:
    Q_DISABLE_COPY(ChartModelControllerPrivate)
};

/* ChartShadowStyle */
struct ChartShadowStyle
{
    ChartShadowStyle();
    void resetDefault();
    bool m_displayShadow;
    QColor m_color;
    QColor m_colorDark;
    int  m_transparency; // 0 - 255
    int m_angle; // - 1- default series angle, 0 - 360 - custom angle
    int m_distance;
};

class ChartAxis;
class ChartSeriesLabel;
class ChartViewItem;
class ChartSeriesItem;
class ChartDataFormula;

class ChartSeriesPrivate : public QObject
{
public:
    QTN_DECLARE_PUBLIC(ChartSeries)
public:
    explicit ChartSeriesPrivate();
    virtual ~ChartSeriesPrivate();
public:
    inline static ChartSeriesPrivate* _get(ChartSeries* series);
    inline static const ChartSeriesPrivate* _get(const ChartSeries* series);
public:
    void setLabel(ChartSeriesLabel* label);
public:
    virtual ChartView* createView(QObject* parent) = 0;
    virtual bool isViewSeries(ChartView* view) const = 0;
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* series, ChartViewItem* areaItem) = 0;
    virtual void correctAxisSideMargins(ChartAxis* axis, qreal minValue, qreal maxValue, qreal& correction);
    virtual int seriesPointValueIndex() const;
    virtual void setView(ChartView* view);
    virtual int defaultShadowAngle() const;
public:
    ChartView* m_view;
    ChartShadowStyle  m_shadowStyle;
    ChartSeriesLabel* m_label;
    ChartDataFormula* m_chartFormula;
    QColor m_color;
    bool m_colorAlternate;
    bool m_visible;

private:
    friend class Chart;
    Q_DISABLE_COPY(ChartSeriesPrivate)
};

inline ChartSeriesPrivate* ChartSeriesPrivate::_get(ChartSeries* series)
{ return &series->qtn_d(); }

inline const ChartSeriesPrivate* ChartSeriesPrivate::_get(const ChartSeries* series)
{ return &series->qtn_d(); }

class ChartFillDrawHelper;
class ChartSeriesPointItem;

class ChartSeriesLabelPrivate : public QObject
{
public:
    QTN_DECLARE_PUBLIC(ChartSeriesLabel)
public:
    explicit ChartSeriesLabelPrivate();
    virtual ~ChartSeriesLabelPrivate();
public:
    inline static ChartSeriesLabelPrivate* _get(ChartSeriesLabel* label);
    inline static const ChartSeriesLabelPrivate* _get(const ChartSeriesLabel* label);
public:
    void init();
public:
    virtual GraphicsItem* createItem(ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
public:
    QColor m_textColor;
    QColor m_backColor;
    QColor m_lineColor;
    bool m_visible;
    QFont m_font;
    bool m_antialiasing;
    bool m_showLines;
    int m_lineLength;
    ChartBorder* m_border;
    ChartFillDrawHelper* m_fillHelper;
    QString m_strFormat;
private:
    Q_DISABLE_COPY(ChartSeriesLabelPrivate);
};

inline ChartSeriesLabelPrivate* ChartSeriesLabelPrivate::_get(ChartSeriesLabel* label)
{ return &label->qtn_d(); }

inline const ChartSeriesLabelPrivate* ChartSeriesLabelPrivate::_get(const ChartSeriesLabel* label)
{ return &label->qtn_d(); }


struct SmartLabelParams
{
    SmartLabelParams() 
        : m_arrangeByDistance(true)
        , m_showSmartLabel(true)
        , m_angleOffset(360)
        , m_smartAngle(-1) 
        , m_maxAllowedDistancePercent(300) 
        , m_smartLabelDistance(DBL_MAX)
        , m_screenPoint()
        , m_labelSize()
        , m_markSize() 
        , m_labelAngle(0.0)
        , m_labelDistance(0){}

    bool m_arrangeByDistance;
    bool m_showSmartLabel;
    int m_angleOffset;
    int m_smartAngle;
    int m_maxAllowedDistancePercent;
    qreal m_smartLabelDistance;

    QPoint m_screenPoint;
    QSize m_labelSize;
    QSize m_markSize;
    qreal m_labelAngle;
    int m_labelDistance;
};

/* ChartSeriesLabelItem */
class ChartSeriesLabelItem : public GraphicsItem
{
    Q_OBJECT
public:
    explicit ChartSeriesLabelItem(ChartSeriesLabel* label, ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
    virtual ~ChartSeriesLabelItem();
public:
    virtual void calculateLayout();
    virtual SmartLabelParams* smartLabel();
public:
    QColor textColor() const;
    QColor borderColor() const;
    QColor linkColor() const;
public:
    ChartSeriesLabel* label() const;
    ChartSeriesPointItem* pointItem() const;
protected:
    ChartSeriesLabel* m_label;
    ChartSeriesPointItem* m_pointItem;
private:
    Q_DISABLE_COPY(ChartSeriesLabelItem)
};

/* ChartSeriesLabelConnectorPainterBase */
class ChartSeriesLabelConnectorPainterBase
{
public:
    explicit ChartSeriesLabelConnectorPainterBase(QPointF startPoint, QPointF finishPoint, QRectF bounds);
public:
    static QRectF calcBorderBoundsForTangentDrawing(const QPointF& point, qreal angle, const QSizeF& textSize, int borderThickness, QRectF& innerBounds);
protected:
    QPointF m_startPoint;
    QPointF m_finishPoint;
    QRectF m_bounds;
};

/* ChartSeriesLabelLineConnectorPainter */
class ChartSeriesLabelLineConnectorPainter : public ChartSeriesLabelConnectorPainterBase
{
public:
    explicit ChartSeriesLabelLineConnectorPainter(QPointF startPoint, QPointF finishPoint, qreal angle, QRectF bounds);
public:
    void drawFillLine(QPainter* p, ChartSeriesLabel* label, const QColor& color);
protected:
    qreal m_angle;
};

class ChartDataPoint;
/* ChartSeriesItem */
class ChartSeriesItem : public GraphicsItem, public ChartLegendInterface
{
public:
    explicit ChartSeriesItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);
    virtual ~ChartSeriesItem();
public:
    virtual void createPointsItem();

    ChartDataTablePrivate* data() const;
    ChartSeries* series() const;
    ChartView* view() const;

    ChartViewItem* viewItem() const;

    QColor beginColor() const;
    QColor endColor() const;

    GraphicsItem* pointsItem() const;
public:
    virtual void calculateLayout();
    virtual void updateRange();
    virtual void addToLegend(ChartLegendItem* item);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual const QString& legendName() const;
protected:
    ChartDataTablePrivate* m_data;
    ChartViewItem* m_viewItem;
    GraphicsItem* m_pointsItem;
    GraphicsItem* m_labelsItem;
private:
    Q_DISABLE_COPY(ChartSeriesItem)
};

QTITAN_END_NAMESPACE


#endif //QTN_CHARTSERIESPRIVATE_H
