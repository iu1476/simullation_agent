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
#ifndef QTN_NAVIGATIONVIEW_H
#define QTN_NAVIGATIONVIEW_H

#include "QtitanDef.h"
#include "QtnNavigationDef.h"
#include "QtnNavigationMaterialWidget.h"
#include "QtnNavigationFrame.h"
#include <QWidget>
#include <QPushButton>

QTITAN_BEGIN_NAMESPACE

class NavigationViewHeader;
class NavigationViewMenuItems;
class NavigationViewBackButton;
class NavigationViewMenuButton;
class NavigationViewItemSeparator;
class NavigationViewItemHeader;
class NavigationViewItem;
class NavigationViewPageItem;
class NavigationViewWidgetItem;
class ScrollWidgetBar;

class QTITAN_EXPORT NavigationView : public QWidget
{
    Q_OBJECT
public:
    NavigationView(QWidget* parent, NavigationFrame* frame = Q_NULL);
    virtual ~NavigationView();
public:
    Qtitan::ExpandingMode expandingMode() const;
    void setExpandingMode(Qtitan::ExpandingMode mode);
    bool isPaneOpen() const;
    void setPaneOpen(bool open);
    int compactModeThresholdWidth() const;
    void setCompactModeThresholdWidth(int width);
    int expandedModeThresholdWidth() const;
    void setExpandedModeThresholdWidth(int width);
    int panelOpenLength() const;
    void setPanelOpenLength(int length);
    int headerLength() const;
    void setHeaderLength(int length);
    using QWidget::addAction;
    QAction* addAction(const QIcon& icon, const QString& text = QString(), QWidget* menu = Q_NULL);
    QAction* addSeparator();
    NavigationViewItem* itemByAction(QAction* action) const;
    NavigationViewItemHeader* addHeader(const QString& text);
    NavigationViewPageItem* addPageItem(const QIcon& icon, const QString& text, QWidget* page);
    NavigationViewPageItem* addPageItem(ushort code, const QString& text, QWidget* page);
    NavigationViewWidgetItem* addWidgetItem(const QIcon& icon, QWidget* widget);
    NavigationViewWidgetItem* addWidgetItem(ushort code, QWidget* widget);
    NavigationViewItem* currentItem() const;
    void setCurrentItem(NavigationViewItem* item);
    void clear();
    void beginUpdate();
    void endUpdate();
    bool isUpdating() const;
    NavigationViewPageItem* settingsItem() const;
    NavigationViewMenuItems* viewMenuItems() const;
    NavigationViewHeader* header() const;
    NavigationFrame* frame() const;
    NavigationViewPageItem* findItemByPage(QWidget* page);
protected:
    virtual void addItem(NavigationViewItem* item);
    virtual void removeItem(NavigationViewItem* item);
    virtual bool event(QEvent* e);
    virtual void resizeEvent(QResizeEvent *event);
    virtual void actionEvent(QActionEvent* event);
    void updateLayout();
protected slots:
    void backButtonClicked();
    void openButtonClicked();
    void menuAnimationFinished();
    void itemDestroyed(QObject* obj);
    void pageNavigated(QWidget* page);
private:
    QList<NavigationViewItem *> m_items;
    Qtitan::ExpandingMode m_expandingMode;
    bool m_paneOpen;
    NavigationViewHeader* m_header;
    NavigationViewMenuItems* m_viewMenuItems;
    NavigationFrame* m_frame;
    QAbstractButton* m_backButton;
    QAbstractButton* m_menuButton;
    int m_compactModeThresholdWidth, m_expandedModeThresholdWidth;
    int m_panelOpenLength, m_headerLength;
    QPropertyAnimation* m_menuAnimation;
    bool m_animationNeeded;
    NavigationViewItem* m_currentItem;
    NavigationViewPageItem* m_settingsItem;
    friend class NavigationViewHeader;
    friend class NavigationViewItemHeader;
    friend class NavigationViewMenuItems;
    friend class NavigationViewFrame;
    Q_DISABLE_COPY(NavigationView)
};

class QTITAN_EXPORT NavigationViewHeader : public QWidget
{
    Q_OBJECT
public:
    NavigationViewHeader(NavigationView* view);
    virtual ~NavigationViewHeader();
    const QString& title() const;
    void setTitle(const QString& title);
protected:
    virtual void paintEvent(QPaintEvent* event);
private:
    NavigationView* m_view;
    QString m_title;
};

class QTITAN_EXPORT NavigationViewMenuButton : public NavigationButton
{
public:
    NavigationViewMenuButton(QWidget* parent);
    virtual QSize sizeHint() const;
    const QIcon& icon() const;
    void setIcon(const QIcon& icon);
protected:
    virtual void paintEvent(QPaintEvent *event);
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
    virtual void enterEvent(QEnterEvent* event);
#else
    virtual void enterEvent(QEvent* event);
#endif
    virtual void leaveEvent(QEvent *event);
private:
    QIcon m_icon;
};

class NavigationViewBackButton : public NavigationButton
{
public:
    NavigationViewBackButton(QWidget* parent);
    virtual QSize sizeHint() const;
protected:
    virtual void paintEvent(QPaintEvent *event);
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
    virtual void enterEvent(QEnterEvent* event);
#else
    virtual void enterEvent(QEvent* event);
#endif
    virtual void leaveEvent(QEvent *event);
private:
};

class QTITAN_EXPORT NavigationViewMenuItems : public NavigationMaterialWidget
{
    Q_OBJECT
public:
    NavigationViewMenuItems(NavigationView* view);
    virtual ~NavigationViewMenuItems();
    ScrollWidgetBar* itemBar() const;
protected:
    virtual void paintEvent(QPaintEvent *event);
    virtual void resizeEvent(QResizeEvent *event);
    void updateLayout();
private:
    NavigationView* m_view;
    ScrollWidgetBar* m_itemBar;
};

class QTITAN_EXPORT NavigationViewItem : public NavigationItem
{
    Q_OBJECT
public:
    explicit NavigationViewItem(NavigationView* view, const QIcon& icon = QIcon(), const QString& text = QString());
    virtual ~NavigationViewItem();
    void setMenu(QWidget* menu);
    virtual QSize sizeHint() const;
protected:
    virtual void paintEvent(QPaintEvent *event);
    virtual void actionChanged();
    NavigationView* view() const;
private:
    NavigationView* m_view;
    QWidget* m_menu;
    bool m_destroyed;
    friend class NavigationView;
};

class QTITAN_EXPORT NavigationViewItemSeparator : public NavigationViewItem
{
public:
    NavigationViewItemSeparator(NavigationView* view);
    virtual ~NavigationViewItemSeparator();
};

class QTITAN_EXPORT NavigationViewItemHeader : public NavigationViewItem
{
public:
    NavigationViewItemHeader(NavigationView* view);
    virtual ~NavigationViewItemHeader();
};

class QTITAN_EXPORT NavigationViewPageItem : public NavigationViewItem
{
    Q_OBJECT
public:
    explicit NavigationViewPageItem(NavigationView* view, const QIcon& icon, const QString& text, QWidget* page = Q_NULL);
    explicit NavigationViewPageItem(NavigationView* view, ushort code, const QString& text, QWidget* page = Q_NULL);
    virtual ~NavigationViewPageItem();
    QWidget* page() const;
    void setPage(QWidget* page);
    Qtitan::TransitionMode transition() const;
    void setTransition(Qtitan::TransitionMode transition);
protected:
    virtual void acceptClick();
private:
    QWidget* m_page;
    Qtitan::TransitionMode m_transition;
};

class QTITAN_EXPORT NavigationViewWidgetItem : public NavigationViewItem
{
    Q_OBJECT
public:
    explicit NavigationViewWidgetItem(NavigationView* view, const QIcon& icon, QWidget* widget);
    explicit NavigationViewWidgetItem(NavigationView* view, ushort code, QWidget* widget);
    virtual ~NavigationViewWidgetItem();
    QWidget* widget() const;
    void setWidget(QWidget* widget);
    virtual QSize sizeHint() const;
protected:
    virtual void resizeEvent(QResizeEvent *event);
private:
    QWidget* m_widget;
};

class QTITAN_EXPORT NavigationViewItemGroup : public NavigationViewItem
{
    Q_OBJECT
public:
    explicit NavigationViewItemGroup(NavigationView* view, const QIcon& icon, const QString& text);
    explicit NavigationViewItemGroup(NavigationView* view, ushort code, const QString& text);
    virtual ~NavigationViewItemGroup();
private:
};

QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATIONVIEW_H

