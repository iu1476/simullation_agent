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
#ifndef QTN_NAVIGATIONBARPRIVATE_H
#define QTN_NAVIGATIONBARPRIVATE_H

#include "QtnPopupMenu.h"
#include "QtnNavigationBar.h"

QTITAN_BEGIN_NAMESPACE

class NavigationBarOverflowMenu;
class NavigationBarOverflowMenuButton : public NavigationButton
{
    Q_OBJECT
public:
    NavigationBarOverflowMenuButton(NavigationBar* navigationBar);
    NavigationBarOverflowMenu* menu() const;
protected:
    virtual void changeEvent(QEvent* event);
    virtual void paintEvent(QPaintEvent* event);
    virtual void mousePressEvent(QMouseEvent* e);
protected Q_SLOTS:
    void overflowClicked(bool);
private:
    NavigationBarOverflowMenu* m_menu;
    Q_DISABLE_COPY(NavigationBarOverflowMenuButton)
};

class NavigationBarOverflowMenu : public PopupMenu
{
public:
    NavigationBarOverflowMenu(NavigationBar* navigationBar);
    void showPopup(const QPoint& pos);
    bool isEmpty() const;
    void clearButtons();
    void addButton(NavigationToolButton* button);
protected:
    virtual void paintEvent(QPaintEvent* event);
    virtual void paintMenuItem(QPainter* painter, QStyleOptionMenuItem* option);
    virtual void changeEvent(QEvent* event);
private:
    QList<NavigationToolButton*> m_buttons;
    Q_DISABLE_COPY(NavigationBarOverflowMenu)
};

QTITAN_END_NAMESPACE


#endif //QTN_NAVIGATIONBARPRIVATE_H

