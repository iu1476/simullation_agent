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
#ifndef QTN_NAVIGATIONMENU_H
#define QTN_NAVIGATIONMENU_H

#include <QPropertyAnimation>

#include "QtitanDef.h"
#include "QtnWindowsColor.h"
#include "QtnNavigationBar.h"
#include "QtnNavigationMaterialWidget.h"

QTITAN_BEGIN_NAMESPACE

class NavigationBar;
class NavigationMenuItem;
class NavigationMainMenuItem;
class NavigationBackstageMenuItem;
class NavigationOpacityWidget;
class NavigationMenuScrollButton;
class ScrollWidgetBar;

class QTITAN_EXPORT NavigationPane : public NavigationMaterialWidget
{
    Q_OBJECT
public:
    explicit NavigationPane(NavigationBar* navigationBar);
    void showPanel();
    void hidePanel();
    const QColor& backgroundColor() const;
protected:
    virtual void showEvent(QShowEvent* event);
    virtual void hideEvent(QHideEvent* event);
    virtual void startShowAnimation();
    virtual void startHideAnimation();
    void paintBackground(QPainter* painter, Qtitan::LayoutArea area);
protected:
    NavigationBar* m_navigationBar;
    QPropertyAnimation* m_moveAnimation;
    QPropertyAnimation* m_opacityAnimation;
    int m_flyoutHeight;
    NavigationOpacityWidget* m_opacityWidget;
protected slots:
    virtual void moveAnimationFinished();
    virtual void opacityAnimationFinished();
Q_SIGNALS:
    void visibleChanged(bool visible);
private:
    Q_DISABLE_COPY(NavigationPane)
};

class QTITAN_EXPORT NavigationMenu : public NavigationPane
{
    Q_OBJECT
public:
    explicit NavigationMenu(NavigationBar* navigationBar);
    virtual ~NavigationMenu();
    void beginUpdate();
    void endUpdate();
    NavigationMenuItem* itemByAction(QAction* action);
    void addItem(NavigationMenuItem* item);
    void removeItem(NavigationMenuItem* item);
    bool autoClose() const;
    void setAutoClose(bool autoClose);
    Qt::Orientation orientation() const;
    void setOrientation(Qt::Orientation orientation);
protected:
    virtual void moveEvent(QMoveEvent *event);
    virtual void resizeEvent(QResizeEvent *event);
    virtual void paintEvent(QPaintEvent *event);
    virtual void actionEvent(QActionEvent* event);
    virtual NavigationMenuItem* createItem(const QIcon& icon, const QString& text) = 0;

    virtual void updateLayout();
    
    virtual void startShowAnimation();
    virtual void startHideAnimation();
    ScrollWidgetBar* m_widgetBar;
    bool m_autoClose;
private:
    friend class NavigationMenuScrollButton;
    friend class NavigationMenuItem;
    Q_DISABLE_COPY(NavigationMenu)
};

class NavigationOpacityWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double opacity READ getOpacity WRITE setOpacity)
public:
    explicit NavigationOpacityWidget(QWidget* parent);
    virtual ~NavigationOpacityWidget();
    double getOpacity() const;
    void setOpacity(double opacity);
    void setContent(const QPixmap& pixmap);
protected:
    virtual void paintEvent(QPaintEvent *event);
private:
    double m_opacity;
    QPixmap m_content;
private:
    Q_DISABLE_COPY(NavigationOpacityWidget)
};


class QTITAN_EXPORT NavigationMenuItem : public NavigationItem
{
    Q_OBJECT
public:
    friend class NavigationMenu;
    explicit NavigationMenuItem(NavigationMenu* parentMenu, const QIcon& icon, const QString& text, const QColor& color);
    virtual ~NavigationMenuItem();
    const QColor& color() const;
    void setColor(const QColor& color);
protected:
    virtual void mousePressEvent(QMouseEvent *event);
    virtual void mouseDoubleClickEvent(QMouseEvent *event);
    virtual void acceptClick();
protected:
    virtual void updateLayout() = 0;
    virtual void actionChanged();
protected:
    NavigationMenu* m_parentMenu;
    QColor m_color;
private:
    Q_DISABLE_COPY(NavigationMenuItem)
};

class QTITAN_EXPORT NavigationMainMenu : public NavigationMenu
{
    Q_OBJECT
public:
    using QWidget::addAction;
    using QWidget::insertAction;
    friend class NavigationMainMenuItem;
    explicit NavigationMainMenu(NavigationBar* navigationBar);
    virtual ~NavigationMainMenu();
    NavigationMainMenuItem* addItem(const QIcon& icon, const QString& text, const QColor& color = WindowsColor(WindowsColor::DefaultColor), NavigationMenu* menu = Q_NULL);
    QAction* addAction(const QIcon& icon, const QString& text, const QColor& color = WindowsColor(WindowsColor::DefaultColor), NavigationMenu* menu = Q_NULL);
    virtual QSize sizeHint() const;
protected:
    virtual void hideEvent(QHideEvent* event);

    virtual void updateLayout();

    virtual NavigationMenuItem* createItem(const QIcon& icon, const QString& text);
private:
    QRect calcMenuRect();
    void updateMenuGeometry();
    QWidget* currentMenu() const;
    void setCurrentMenu(QWidget* menu);
    QWidget* m_currentMenu;
private:
    Q_DISABLE_COPY(NavigationMainMenu)
};

class QTITAN_EXPORT NavigationMainMenuItem : public NavigationMenuItem
{
    Q_OBJECT
public:
    explicit NavigationMainMenuItem(NavigationMainMenu* parentMenu, const QIcon& icon, const QString& text, const QColor& color);
    virtual ~NavigationMainMenuItem();
    NavigationMainMenu* parentMenu() const;
    NavigationMenu* menu() const;
    void setMenu(NavigationMenu* menu);
    virtual QSize sizeHint() const;
protected:
    virtual void paintEvent(QPaintEvent *event);
    virtual void acceptClick();
    void setMenuVisible(bool visible);
    bool isMenuVisible() const;
    virtual void updateLayout();
private:
    NavigationMenu* m_menuWidget;
private Q_SLOTS:
    void menuVisibleChanged(bool visible);
private:
    Q_DISABLE_COPY(NavigationMainMenuItem)
};

class QTITAN_EXPORT NavigationBackstageMenu : public NavigationMenu
{
    Q_OBJECT
public:
    using QWidget::addAction;
    using QWidget::insertAction;
    explicit NavigationBackstageMenu(NavigationBar* navigationBar);
    virtual ~NavigationBackstageMenu();
    NavigationBackstageMenuItem* addItem(const QString& groupName, const QIcon& icon, const QString& text, const QColor& color = WindowsColor(WindowsColor::DefaultColor));
    QAction* addAction(const QString& groupName, const QIcon& icon, const QString& text, const QColor& color = WindowsColor(WindowsColor::DefaultColor));
    virtual QSize sizeHint() const;
protected:
    virtual void paintEvent(QPaintEvent *event);

    virtual void updateLayout();

    virtual NavigationMenuItem* createItem(const QIcon& icon, const QString& text);
private:
    friend class NavigationBackstageMenuItem;
    Q_DISABLE_COPY(NavigationBackstageMenu)
};

class QTITAN_EXPORT NavigationBackstageMenuItem : public NavigationMenuItem
{
    Q_OBJECT
public:
    explicit NavigationBackstageMenuItem(NavigationBackstageMenu* parentMenu, const QIcon& icon, const QString& text, const QColor& color);
    NavigationBackstageMenu* parentMenu() const;
    virtual QSize sizeHint() const;
    const QString& groupName() const;
    void setGroupName(const QString& groupName);
protected:
    virtual void paintEvent(QPaintEvent *event);
    virtual void acceptClick();
    virtual void updateLayout();
private:
    QString m_groupName;
private:
    Q_DISABLE_COPY(NavigationBackstageMenuItem)
};

QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATIONMENU_H


