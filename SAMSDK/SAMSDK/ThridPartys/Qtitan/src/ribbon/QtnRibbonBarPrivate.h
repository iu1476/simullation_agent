/****************************************************************************
**
** Qtitan Library by Developer Machines (Microsoft-Ribbon implementation for Qt.C++)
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
#ifndef QTN_RIBBONBARPRIVATE_H
#define QTN_RIBBONBARPRIVATE_H

#include <QStack>
#include <QLabel>
#include <QPointer>
#include <QPropertyAnimation>

#include "QtnMaterialWidget.h"
#include "QtnRibbonPopup.h"
#include "QtnRibbonTabBar.h"
#include "QtnRibbonCustomizePage.h"
#include "QtnRibbonQuickAccessBar.h"
#include "QtnRibbonTitleBarWidgetPrivate.h"
#include "QtnRibbonSystemMenu.h"


QTITAN_BEGIN_NAMESPACE

#define _qtn_Index                  "Index"
#define _qtn_Wrap                   "Wrap"
#define _qtn_Wrap_Group             "WrapGroup"

#define _qtn_Begin_Group            "BeginToolBarGroup"
#define _qtn_Group                  "ToolBarGroup"
#define _qtn_End_Group              "EndToolBarGroup"

#define _qtn_Index_Group            "IndexGroup"
#define _qtn_Switch_Count           "SwitchCount"
#define _qtn_KeyTip                 "Qtitan::KeyTip"

class RibbonBarBanner : public QLabel
{
public:
    RibbonBarBanner(QWidget* parent);
public:
    Qt::AlignmentFlag alignment() const  { return m_alignment; }
    void setAlignment(Qt::AlignmentFlag alignment) { m_alignment = alignment; }
protected:
    virtual void paintEvent(QPaintEvent* p);
private:
    Qt::AlignmentFlag m_alignment;
};

class TitleBarStyleOption;
class RibbonBackstageCloseButton;
class MenuMinimizedGroups;
class RibbonKeyTip;
class RibbonCustomizeManager;

/* RibbonToolTip */
class RibbonToolTipManager : public QObject
{
public:
    explicit RibbonToolTipManager(QObject* parent);
    ~RibbonToolTipManager() override;
protected:
    bool showToolTip(const QPoint& pos, QWidget* w);
protected:
    bool eventFilter(QObject*, QEvent* event) override;
};

class RibbonBarPrivate;

/* RibbonBarView */
class RibbonBarView : public MaterialWidget
{
public:
    RibbonBarView(RibbonBar* ribbonBar);
protected:
    void paintEvent(QPaintEvent* event) override;
private:
    RibbonBar* m_ribbonBar;
};

/* RibbonBarPrivate */
class RibbonBarPrivate : public QObject
{
public:
    Q_OBJECT
    QTN_DECLARE_PUBLIC(RibbonBar)
public:
    explicit RibbonBarPrivate();
    virtual ~RibbonBarPrivate();
    inline static RibbonBarPrivate* _get(RibbonBar* ribbon)
    { return &ribbon->qtn_d(); }
    inline static const RibbonBarPrivate* _get(const RibbonBar* ribbon)
    { return &ribbon->qtn_d(); }
    static RibbonBar* findRibbonBar(const QWidget* widget);
public:
    void init();
    void setMetricsDirty();
    void updateLayout();
    void layoutCorner();
    void createRibbonTitleBarWidget();
    void deleteRibbonTitleBarWidget();
    void setBackstageViewVisible(bool visible);
    void updateQuickAccessBarPosition();

    QAction* createSystemButton(const QIcon& icon, const QString& text);

    void insertPage(int index, RibbonPage* page);
    void removePage(int index, bool deletePage = true);
    int pageIndex(RibbonPage* page) const;

    inline bool isIndexValid(int index) const;
    inline int tabBarHeight() const;
    int backstageViewTop() const;

    QMenu* createContextMenu();
    void setKeyTipsActive(bool active);
    bool isKeyTipsActive() const {
        return m_keyTipsActive;
    }
    void showKeyTips(QWidget* w);
    void hideKeyTips();
    void createKeyTips();
    void createGroupKeyTips();
    void createWidgetKeyTips(RibbonGroup* group, QWidget* widget, const QString& prefix, const QRect& rcGroups, bool visible);
    bool createPopupKeyTips(QMenu* menu);
    void calcPositionKeyTips();
    int rowItemHeight() const;
    int rowItemCount() const;
    void createCustomizeDialog();
    void showPagePopup(RibbonPage* page);
    void hidePagePopup();
    bool isPagePopupVisible() const;
    void preparePages();
    QWidget* getPageParent();
    WindowTitleBar* findTitleBar() const;
    bool isUpdating() const;
    QMargins pageContentMargins() const;
    QMargins groupContentMargins() const;
    MaterialWidget* material() const;
    int extendedTitleBarHeight() const;
    int groupTitleHeight() const;
    QFont getPageFont() const;
public Q_SLOTS:
    void toggledCustomizeBar();
    void toggledQuickAccessBarPos();
    void toggledMinimized();
    void toggledSimplifiedMode(bool);
    void currentChanged(int index);
    void currentAboutToBeChanged(int index, bool& changed);
    void activePageAnimationFinished();
    void activePageAnimationValueChanged(const QVariant&);
protected:
    bool isTitleBarCustomizationSupported() const;
    void changed(bool dirty = false);
    void updateMetrics();
    int calcTabBarHeight() const;
    int calcGroupTitleHeight() const;
#if (QT_VERSION >= QT_VERSION_CHECK(5, 0, 0))
    void updateTitleBar();
#endif
    void updateFont(RibbonPage* page) const;
    void updateLayoutRects();
    bool updateOverflowButton();
    void updateTitleBarWidget();
    void updateActivePageLayout(RibbonPage* activePage, bool animated);
    bool pressTipCharEvent(const QKeyEvent* key);
    virtual bool eventFilter(QObject*, QEvent* event);
private:
    bool m_metricsDirty;
    QMargins m_pageContentMargins;
    QMargins m_groupContentMargins;
    QPropertyAnimation* m_activePageAnimation;
    RibbonBarView* m_view;

    int m_ribbonItemHeight;
    int m_groupTitleHeight;

    QRect m_tabBarRect;
    QRect m_contextualTabBarRect;
    QRect m_pageContentRect;
    QRect m_pageWindowRect;

    QRect m_bannerRect;
    QRect m_overflowButtonRect;
    QRect m_sysButtonRect;
    QRect m_quickBarRect;
    QSize m_sizeHint;
    QRect getPageFrameRect() const;
public:
    RibbonToolTipManager* m_ribbonToolTipManager;
    RibbonTitleBarWidget* m_ribbonTitleBarWidget;
    QAction* m_simplifiedAction;
    RibbonTabBar* m_ribbonTabBar;
    RibbonPagePopup* m_pagePopup;
    RibbonQuickAccessBar* m_quickAccessBar; 
    RibbonSystemButton* m_systemButton;
    RibbonBarBanner* m_banner;
    RibbonOverflowMenuButton* m_overflowMenuButton;
    QVector<QWidget*> m_visibleWidgets;
    QVector<QAction*> m_visibleActions;

    bool m_titleBarCustomized;
    bool m_saveVisibleSysMenu;
    bool m_contextualTabsVisible;
    bool m_minimizationEnabled;
    bool m_simplifiedMode;
    Qt::LayoutDirection m_expandDirection;
    bool m_minimized;
    bool m_keyTipsActive;
    bool m_keyTipsReadyToActivate;
    bool m_keyTipsComplement;
    bool m_keyTipsEnabled;
	bool m_titleGroupsVisible;
	bool m_showTitleOnly;
    QPointer<QWidget> m_keyboardFocusWidget;
    RibbonBar::BarPosition m_quickAccessBarPosition;
    RibbonBar::BarPosition m_tabBarPosition;

    QList<RibbonKeyTip*> m_keyTips;
    QStack<QWidget*> m_levels;
    int m_countKey;

    QStyle::SubControl m_hoveredSubControl;
    QStyle::SubControl m_activeSubControl;

    QPixmap m_titleBackground;
    RibbonCustomizeManager* m_customizeManager;
    RibbonCustomizeDialog* m_customizeDialog;
protected:
    int m_rowItemCount;
    int m_updateLayoutCount;
    bool m_destoying;
private:
    Q_DISABLE_COPY(RibbonBarPrivate)
};

/*! \internal */
inline bool RibbonBarPrivate::isIndexValid(int index) const
{ return m_ribbonTabBar->isIndexValid(index); }

/*! \internal */
inline int RibbonBarPrivate::tabBarHeight() const
{ return m_ribbonTabBar->height(); }

template<class T>
const T* qtn_getParentWidget(const QWidget* widget)
{
    while (widget)
    {
        if (const T* parent = qobject_cast<const T*>(widget))
            return parent;
        widget = widget->parentWidget();
    }
    return Q_NULL;
}

template<class T>
static QWidget* qtn_getPrevParentWidget(QWidget* pWidget)
{
    if (qobject_cast<T*>(pWidget))
        return Q_NULL;

    QWidget* pPrevWidget = pWidget;
    while (pWidget)
    {
        pWidget = pWidget->parentWidget();
        if (qobject_cast<T*>(pWidget))
            return pPrevWidget;
        else
            pPrevWidget = pWidget;
    }
    return Q_NULL;
}

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONPRIVATE_H


