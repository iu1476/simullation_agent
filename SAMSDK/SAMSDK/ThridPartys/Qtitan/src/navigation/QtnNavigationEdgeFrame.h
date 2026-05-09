/****************************************************************************
**
** Qtitan Library by Developer Machines (Navigation UI for Qt.C++)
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
#ifndef QTN_NAVIGATIONEDGEFRAME_H
#define QTN_NAVIGATIONEDGEFRAME_H

#include "QtnNavigationFrame.h"

QTITAN_BEGIN_NAMESPACE

class NavigationTabBar;
class QTITAN_EXPORT NavigationEdgeFrame : public NavigationFrame
{
    Q_OBJECT
    Q_PROPERTY(bool addPageButtonVisible READ isAddPageButtonVisible WRITE setAddPageButtonVisible)
    Q_PROPERTY(bool expandButtonVisible READ isExpandButtonVisible WRITE setExpandButtonVisible)
public:
    NavigationEdgeFrame(QWidget* parent = Q_NULL);
    virtual ~NavigationEdgeFrame();
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    void setAddPageButtonVisible(bool visible);
    bool isAddPageButtonVisible() const;
    void setExpandButtonVisible(bool visible);
    bool isExpandButtonVisible() const;
    bool isExpanded() const;
Q_SIGNALS:
    void pageRequested();
protected Q_SLOTS:
    void setExpanded(bool expanded);
    void setCurrentPage(int index);
    void closePage(int index);
protected:
    void updateLayout() override;
    bool navigateInternal(QWidget* page, const QString& title, const QIcon& icon, Qtitan::TransitionMode transition) override;
    void pageDestroyed(QObject* obj) override;
    void pageAdded(QWidget* page, const QString& title, const QIcon& icon);
    void pageRemoved(QWidget* page);
    void setDestroyed();
    QRect getPageRect() const override;
protected:
    void resizeEvent(QResizeEvent* event) override;
private:
    bool m_destroyed;
    NavigationTabBar* m_tabBar;
private:
    friend class NavigationEdgeView;
    Q_DISABLE_COPY(NavigationEdgeFrame);
};

QTITAN_END_NAMESPACE

#endif // QTN_NAVIGATIONEDGEFRAME_H
