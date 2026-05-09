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
#ifndef QTN_CHARTSERIES_H
#define QTN_CHARTSERIES_H

#include <QColor>
#include <QFont>

#include "QtnChartObject.h"

class QAbstractItemModel;

QTITAN_BEGIN_NAMESPACE

#define DEFAULT_RANGE (-2147483647 - 1)
class ChartModelControllerPrivate;
/* ChartModelController */
class QTITAN_EXPORT ChartModelController : public QObject
{
    Q_OBJECT
public:
    explicit ChartModelController(ChartModelControllerPrivate& d, QObject* parent);
    virtual ~ChartModelController();
public:
    QAbstractItemModel* model() const;
    void setModel(QAbstractItemModel* model);

    Qt::Orientation orientation() const;
    void setOrientation(Qt::Orientation orientation);

    int axisXColumn() const;
    void setAxisXColumn(int column);

    int axisYColumn() const;
    void setAxisYColumn(int column);

    void rowRange(int& begin, int& end) const;
    void setRowRange(int begin = DEFAULT_RANGE, int end = DEFAULT_RANGE);

    int axisXRow() const;
    void setAxisXRow(int row);

    int axisYRow() const;
    void setAxisYRow(int row);

    void columnRange(int& begin, int& end) const;
    void setColumnRange(int begin = DEFAULT_RANGE, int end = DEFAULT_RANGE);
protected:
    QTN_DECLARE_PRIVATE(ChartModelController)
private:
    Q_DISABLE_COPY(ChartModelController)
};

class ChartAxis;
class ChartView;
class ChartDataFormula;
class ChartDataTablePrivate;
class ChartSeriesLabel;
class ChartSeriesPrivate;

class QTITAN_EXPORT ChartSeries : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(bool isAlternateColor READ isAlternateColor WRITE setAlternateColor)
    Q_PROPERTY(bool isVisible READ isVisible WRITE setVisible)
    Q_PROPERTY(bool isShadow READ isShadow WRITE setShadow)
public:
    virtual ~ChartSeries();
public:
    ChartSeriesLabel* label() const;

    const QColor& color() const;
    void setColor(const QColor& color);
        
    void setAlternateColor(bool alternate);
    bool isAlternateColor() const;

    void setVisible(bool visible);
    bool isVisible() const;

    void setShadow(bool shadow);
    virtual bool isShadow() const;

    int shadowAngle() const;
    int shadowTransparency() const;

    void setDataFormula(ChartDataFormula* formula, bool redraw = true);
    ChartDataFormula* dataFormula() const;

    ChartView* view();
    void internalUpdate(ChartObject::UpdateOptions opt = ChartObject::UpdateView);
protected:
    virtual ChartDataTablePrivate* data() const = 0;
protected:
    ChartSeries(ChartSeriesPrivate& d, QObject* parent);
protected:
    QTN_DECLARE_PRIVATE(ChartSeries)
private:
    friend class ChartPrivate;
    friend class Chart2DItem;
    friend class ChartModelControllerPrivate;
    Q_DISABLE_COPY(ChartSeries);
};

class ChartDataPoint;
class ChartBorder;
class ChartFillDrawHelper;
class GraphicsItem;
class ChartSeriesPointItem;
class ChartSeriesLabelPrivate;

/* ChartSeriesLabel */
class QTITAN_EXPORT ChartSeriesLabel : public ChartObject
{
    Q_OBJECT
    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)
    Q_PROPERTY(QFont font READ font WRITE setFont NOTIFY fontChanged)
    Q_PROPERTY(bool showLines READ showLines WRITE setShowLines)
    Q_PROPERTY(bool lineLength READ lineLength WRITE setLineLength)
    Q_PROPERTY(bool visible READ isVisible WRITE setVisible NOTIFY visibleChanged)
public:
    explicit ChartSeriesLabel(QObject* p);
    virtual ~ChartSeriesLabel();
public:
    void setTextColor(const QColor& color);
    const QColor& textColor() const;

    const QFont& font() const;
    void setFont(const QFont& font);

    void setShowLines(bool showLines);
    bool showLines() const;

    void setLineLength(int lineLength);
    int lineLength() const;

    void setVisible(bool visible);
    bool isVisible() const;

    void setAntialiasing(bool antialiasing);
    bool antialiasing() const;

    const QString& format() const;
    void setFormat(const QString& format);

    virtual QString pointLabel(ChartDataPoint* point, int valueIndex = -1) const;

    void setBorderColor(const QColor& color);
    const QColor& borderColor() const;

    void setBackgroundColor(const QColor& color);
    const QColor& backgroundColor() const;

    void setLineColor(const QColor& color);
    const QColor& lineColor() const;
Q_SIGNALS:
    void fontChanged(QFont font);
    void visibleChanged(bool visible);
protected:
    ChartSeriesLabel(ChartSeriesLabelPrivate& d, QObject* p);
private:
    ChartBorder* border() const;
protected:
    QTN_DECLARE_PRIVATE(ChartSeriesLabel)
private:
    friend class ChartSliceLabelItem;
    friend class Chart2DViewSeriesLabelItem;
    friend class ChartPyramidSeriesLabelItem;
    friend class ChartPolarPointSeriesLabelItem;
    Q_DISABLE_COPY(ChartSeriesLabel);
};

QTITAN_END_NAMESPACE


#endif //QTN_CHARTSERIES_H
