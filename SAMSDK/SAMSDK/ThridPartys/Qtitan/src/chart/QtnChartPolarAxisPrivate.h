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
#ifndef QTN_CHARTPOLARAXISPRIVATE_H
#define QTN_CHARTPOLARAXISPRIVATE_H

#include "QtnChartAxisPrivate.h"
#include "QtnChartAxisItemPrivate.h"
#include "QtnChartPolarAxis.h"

QTITAN_BEGIN_NAMESPACE

class ChartPolarAxisXPrivate : public ChartAxisPrivate
{
public:
    QTN_DECLARE_EX_PUBLIC(ChartPolarAxisX)
public:
    explicit ChartPolarAxisXPrivate();
    virtual ~ChartPolarAxisXPrivate();
    void init();
public:
    virtual ChartAxisItem* createItem(GraphicsItem* parentItem);
private:
    Q_DISABLE_COPY(ChartPolarAxisXPrivate)
};

/* ChartPolarSeriesPrivate */
class ChartPolarAxisYPrivate : public ChartAxisPrivate
{
public:
    QTN_DECLARE_EX_PUBLIC(ChartPolarAxisY)
public:
    explicit ChartPolarAxisYPrivate();
    virtual ~ChartPolarAxisYPrivate();
    void init();
public:
    virtual ChartAxisItem* createItem(GraphicsItem* parentItem);
private:
    Q_DISABLE_COPY(ChartPolarAxisYPrivate)
};

class ChartPolarViewItem;
/* ChartPolarAxisItem */
class ChartPolarAxisItem : public ChartAxisItem
{
public:
    ChartPolarAxisItem(ChartAxis* axis, GraphicsItem* parentItem);
    ~ChartPolarAxisItem();
public:
    virtual void paintGridLines(QPainter* p) = 0;
    virtual void paintInterlaced(QPainter* p) = 0;
    virtual void paintConstantLines(QPainter* p, bool behind) = 0;
    virtual void paintStrips(QPainter* p) = 0;
public:
    ChartPolarViewItem* viewItem() const;
public:
    bool isPolygonAreaStyle() const;
};

/* ChartPolarAxisXItemTick */
class ChartPolarAxisXItemTick
{
public:
    qreal m_value;
    QString m_strLabel;
    QSize m_szBounds;
    QSizeF m_szLabel;
    QPointF m_ptLocation;
};

/* ChartPolarAxisXItem */
class ChartPolarAxisXItem : public ChartPolarAxisItem
{
public:
    ChartPolarAxisXItem(ChartAxis* axis, GraphicsItem* parentItem);
    ~ChartPolarAxisXItem();
public:
    virtual void paint(QPainter* p);
    virtual void paintGridLines(QPainter* p);
    virtual void paintInterlaced(QPainter* p);
    void paintTickMarks(QPainter* p);
    void paintLabels(QPainter* p);
    virtual void paintConstantLines(QPainter* p, bool behind);
    virtual void paintStrips(QPainter* p);

    virtual void createItem();
    virtual void calcSize(const QRect& rectArea, int labelSize = -1);
    virtual void setBoundingRect(const QRect& boundingRect);

    qreal valueToAngle(qreal nValue) const;
    int size() const;
protected:
    void createTickMarks();
public:
    QVector<ChartPolarAxisXItemTick> m_arrTicks;
    QVector<qreal> m_arrMinorTicks;
protected:
    QRect m_rcBounds;
    int m_size;

    qreal m_minValue;
    qreal m_maxValue;

    QPoint m_ptCenter;
    int m_radius;
};

class ChartPolarAxisYItemTick
{
public:
    qreal m_value;
    QString m_strLabel;
    QSize m_szBounds;
    QSizeF m_szLabel;
};

/* ChartPolarAxisYItem */
class ChartPolarAxisYItem : public ChartPolarAxisItem
{
public:
    ChartPolarAxisYItem(ChartAxis* pAxis, GraphicsItem* pParentView);
    ~ChartPolarAxisYItem();
public:
    virtual void paint(QPainter* p);
    virtual void paintGridLines(QPainter* p);
    virtual void paintInterlaced(QPainter* p);
    void paintTickMarks(QPainter* p);
    void paintLabels(QPainter* p);
    virtual void paintConstantLines(QPainter* p, bool behind);
    virtual void paintStrips(QPainter* p);

    virtual void createItem();
    virtual void calcSize(const QRect& rectArea, int labelSize = -1);

    virtual void setBoundingRect(const QRect& boundingRect);

    int size() const;

    qreal valueToRadius(qreal dValue) const;
protected:
    void createTickMarks(QRect rcDiagram);
public:
    QVector<ChartPolarAxisYItemTick> m_arrTicks;
    QVector<qreal> m_arrMinorTicks;

protected:
    QRect m_rcBounds;
    QRect m_rcPaneBounds;
    int m_size;

    QPoint m_ptCenter;
    int m_radius;
};

QTITAN_END_NAMESPACE

#endif // QTN_CHARTPOLARAXISPRIVATE_H
