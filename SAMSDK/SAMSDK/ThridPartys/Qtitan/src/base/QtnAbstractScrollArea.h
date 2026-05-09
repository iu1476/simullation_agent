/****************************************************************************
**
** Qtitan Library by Developer Machines (Components for Qt.C++)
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
#ifndef QTN_ABSTRACTSCROLLAREA_H
#define QTN_ABSTRACTSCROLLAREA_H

#include <QAbstractScrollArea>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class AbstractScrollAreaPrivate;
class QTITAN_BASE_EXPORT AbstractScrollArea : public QAbstractScrollArea
{
    Q_OBJECT
public:
    explicit AbstractScrollArea(QWidget* parent = Q_NULL);
    ~AbstractScrollArea() override;
    void setupViewport(QWidget* viewport) override;
    void setScrollBarsTransparent(bool transparent);
    bool isScrollBarsTransparent() const;
    bool isKineticAnimationEnabled() const;
    void setKineticAnimationEnabled(bool enabled);
    qreal horizontalOffset() const;
    void setHorizontalOffset(qreal offset);
    qreal verticalOffset() const;
    void setVerticalOffset(qreal offset);
    void scrollTo(qreal x, qreal y);
    virtual void invalidate(const QRect& rect = QRect());
    virtual double scaleFactor() const;
    virtual bool setScaleFactor(double factor);
    virtual QPointF mapToViewport(const QPointF& localPosition);
    virtual QPointF mapFromViewport(const QPointF& viewportPostion);
    virtual bool scrollToViewport(const QPointF& viewportPosition, const QPointF& localPosition);
protected:
    QSize viewportSizeHint() const override;
    void mouseMoveEvent(QMouseEvent*) override;
    void wheelEvent(QWheelEvent* event) override;
    bool viewportEvent(QEvent* e) override;
private:
    QTN_DECLARE_PRIVATE(AbstractScrollArea)
    Q_DISABLE_COPY(AbstractScrollArea)
};

QTITAN_END_NAMESPACE


#endif //QTN_ABSTRACTSCROLLAREA_H

