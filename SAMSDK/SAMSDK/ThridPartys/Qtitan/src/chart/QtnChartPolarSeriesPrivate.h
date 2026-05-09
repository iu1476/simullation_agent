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
**  criminal penalties and will be prosecuted to the qMaximum extent 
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
#ifndef QTN_CHARTPOLARSERIESPRIVATE_H
#define QTN_CHARTPOLARSERIESPRIVATE_H

#include "QtnChartView.h"
#include "QtnChartPolarSeries.h"
#include "QtnChartPointSeriesPrivate.h"

QTITAN_BEGIN_NAMESPACE

class ChartPolarSeriesPrivate : public ChartSeries2DPrivate
{
public:
    explicit ChartPolarSeriesPrivate();
    virtual ~ChartPolarSeriesPrivate();
public:
    virtual ChartView* createView(QObject* parent);
    virtual bool isViewSeries(ChartView* view) const;
private:
    Q_DISABLE_COPY(ChartPolarSeriesPrivate)
};

class ChartPolarAxisItem;
/* ChartPolarViewSeriesItem */
class ChartPolarViewSeriesItem : public ChartSeriesItem
{
protected:
    ChartPolarViewSeriesItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);

public:
    ChartPolarAxisItem* axisItemX() const;
    ChartPolarAxisItem* axisItemY() const;

    QPointF screenPoint(qreal x, qreal y) const;

    virtual void afterUpdateRange();
    virtual void beforeUpdateRange();

protected:
    ChartPolarAxisItem* m_axisItemX;
    ChartPolarAxisItem* m_axisItemY;

private:
    Q_DISABLE_COPY(ChartPolarViewSeriesItem)
    friend class ChartPolarViewItem;
};

/* ChartPolarPointSeries2DPrivate */
class ChartPolarPointSeries2DPrivate : public ChartPolarSeriesPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPolarPointSeries2D)
public:
    explicit ChartPolarPointSeries2DPrivate();
    virtual ~ChartPolarPointSeries2DPrivate();
public:
    void init();
public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);
public:
    ChartMarker* m_marker;
private:
    Q_DISABLE_COPY(ChartPolarPointSeries2DPrivate)
};

class ChartPolarLineSeries2DPrivate : public ChartPolarPointSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPolarLineSeries2D)
public:
    explicit ChartPolarLineSeries2DPrivate();
    virtual ~ChartPolarLineSeries2DPrivate();

public:
    void init();

public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);

public:
    ChartLineDrawHelper* m_lineHelper;

private:
    Q_DISABLE_COPY(ChartPolarLineSeries2DPrivate)
};

class ChartPolarSplineSeries2DPrivate : public ChartPolarLineSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPolarSplineSeries2D)
public:
    explicit ChartPolarSplineSeries2DPrivate();
    virtual ~ChartPolarSplineSeries2DPrivate();
public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);

private:
    Q_DISABLE_COPY(ChartPolarSplineSeries2DPrivate)
};

class ChartPolarAreaSeries2DPrivate : public ChartPolarPointSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPolarAreaSeries2D)
public:
    explicit ChartPolarAreaSeries2DPrivate();
    virtual ~ChartPolarAreaSeries2DPrivate();
public:
    void init();

public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);

public:
    int m_transparency;
    ChartBorder* m_border;
    ChartFillDrawHelper* m_fillHelper;

private:
    Q_DISABLE_COPY(ChartPolarAreaSeries2DPrivate)
};

class ChartPolarSplineAreaSeries2DPrivate : public ChartPolarAreaSeries2DPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPolarSplineAreaSeries2D)
public:
    explicit ChartPolarSplineAreaSeries2DPrivate();
    virtual ~ChartPolarSplineAreaSeries2DPrivate();

public:
    virtual ChartSeriesItem* createItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);
private:
    Q_DISABLE_COPY(ChartPolarSplineAreaSeries2DPrivate)
};

/* ChartPolarPointSeriesLabelPrivate */
class ChartPolarPointSeriesLabelPrivate : public ChartPointSeriesLabelPrivate
{
    QTN_DECLARE_EX_PUBLIC(ChartPolarPointSeriesLabel)
public:
    explicit ChartPolarPointSeriesLabelPrivate();
    virtual ~ChartPolarPointSeriesLabelPrivate();

public:
    virtual GraphicsItem* createItem(ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);

private:
    Q_DISABLE_COPY(ChartPolarPointSeriesLabelPrivate)
};

class ChartPolarPointSeriesLabelItem : public ChartSeriesLabelItem
{
public:
    ChartPolarPointSeriesLabelItem(ChartSeriesLabel* label, ChartSeriesPointItem* pointItem, GraphicsItem* parentItem);
    virtual ~ChartPolarPointSeriesLabelItem();

public:
    virtual void paint(QPainter* p);
    void paint(QPainter* p, const QPointF& basePosition, qreal baseAngle, const QString& text);

    virtual QPointF basePosition() const;
    virtual qreal baseAngle() const;
    virtual QSizeF baseSize() const;

    virtual void calculateLayout();
    virtual SmartLabelParams* smartLabel();
    void calculateLayout(const QPointF& basePosition, qreal baseAngle, const QString& text);

protected:
    QRect formRect() const;

protected:
    SmartLabelParams m_smartLabelParams;

private:
    Q_DISABLE_COPY(ChartPolarPointSeriesLabelItem)
};

class ChartPolarPointSeriesItem : public ChartPolarViewSeriesItem
{
public:
    explicit ChartPolarPointSeriesItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);
    virtual ~ChartPolarPointSeriesItem();

protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);

public:
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);

private:
    Q_DISABLE_COPY(ChartPolarPointSeriesItem)
};

class ChartPolarPointSeriesPointItem : public ChartSeriesPointItem
{
public:
    explicit ChartPolarPointSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
    virtual ~ChartPolarPointSeriesPointItem();

public:
    virtual void paint(QPainter* p);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);

public:
    QPointF screenPoint() const;

private:
    Q_DISABLE_COPY(ChartPolarPointSeriesPointItem)
};

class ChartPolarLineSeriesItem : public ChartPolarViewSeriesItem
{
public:
    ChartPolarLineSeriesItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);

protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);

public:
    virtual void paint(QPainter* p);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);
private:
    Q_DISABLE_COPY(ChartPolarLineSeriesItem)
};

class ChartPolarSplineSeriesItem : public ChartPolarLineSeriesItem
{
public:
    ChartPolarSplineSeriesItem(ChartDataTablePrivate* series, ChartViewItem* areaItem);

protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);
public:
    virtual void paint(QPainter* p);

private:
    Q_DISABLE_COPY(ChartPolarSplineSeriesItem)
};

class ChartPolarViewLineSeriesItem : public ChartPolarViewSeriesItem
{
public:
    ChartPolarViewLineSeriesItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);

protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);

public:
    virtual void paint(QPainter* p);
    virtual void drawLegendComponent(QPainter* p, const QRect& boundingRect);

public:
    QColor startColor() const;
    QColor finalColor() const;
    QColor borderColor() const;
private:
    Q_DISABLE_COPY(ChartPolarViewLineSeriesItem)
};

class ChartPolarSplineAreaSeriesItem : public ChartPolarViewLineSeriesItem
{
public:
    ChartPolarSplineAreaSeriesItem(ChartDataTablePrivate* data, ChartViewItem* areaItem);

public:
    virtual void paint(QPainter* p);

protected:
    virtual ChartSeriesPointItem* createSeriesPointItem(ChartDataPoint* point, GraphicsItem* parentItem);

private:
    Q_DISABLE_COPY(ChartPolarSplineAreaSeriesItem)
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPOLARSERIESPRIVATE_H
