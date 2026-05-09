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
#ifndef QTN_RIBBONPAGEPRIVATE_H
#define QTN_RIBBONPAGEPRIVATE_H

#include <QBasicTimer>

#include "QtnRibbonPopup.h"
#include "QtnRibbonTabBar.h"
#include "QtnRibbonControls.h"

QTITAN_BEGIN_NAMESPACE

/* RibbonPagePrivate */
class RibbonPagePrivate : public QObject
{
    Q_OBJECT
    QTN_DECLARE_PUBLIC(RibbonPage)
public:
    explicit RibbonPagePrivate();
    virtual ~RibbonPagePrivate();
public:
    inline static RibbonPagePrivate* _get(RibbonPage* page)
    { return &page->qtn_d(); }
    inline static const RibbonPagePrivate* _get(const RibbonPage* page)
    { return &page->qtn_d(); }
public:
    void init();
    void setRibbonBar(RibbonBar* ribbonBar);
    void setAssociativeTab(RibbonTab* tab);
    RibbonTab* associativeTab() const;
    bool validateGroupIndex(int index) const { return index >= 0 && index < m_groupList.count(); }
    void removeGroup(int index, bool deleteGroup);
    int groupIndex(RibbonGroup* page) const;

    int groupsLength() const;
#if 0
    int calcReducedGroupsWidth() const;
#endif
    void setScrollButtonsVisible(bool scrollLeft, bool scrollRight);
    void showGroupScroll(bool onlyCalc);
    void scrollGroupAnimate();
    void startScrollGropsAnimate(int groupScrollPos, int scrollPosTarget);
    bool simplifiedMode() const;
    bool isOverflowMenuIsEmpty() const;
public:
    virtual bool eventFilter(QObject*, QEvent* event);
public Q_SLOTS:
    void pressLeftScrollButton();
    void pressRightScrollButton();
    void forcedStopScrollTimer();
public:
    void updateLayout(bool updateScroll = true);
    int calculateGroupsWidth();
    int adjustGroups(int leftOffset, int actualWidth);
    bool collapseGroups(int& leftOffset, int actualWidth, RibbonControlSizeDefinition::GroupSize size, bool adjust);
    bool expandGroups(int& leftOffset, int actualWidth, RibbonControlSizeDefinition::GroupSize size, bool adjust);
    RibbonControlSizeDefinition::GroupSize getMinGroupSize() const;
    RibbonControlSizeDefinition::GroupSize getMaxGroupSize() const;
    bool isPopupMode() const;
public:
    RibbonBar* m_ribbonBar;
    RibbonOverflowMenu* m_overflowMenu;
    RibbonGroupScrollButton* m_scrollLeftButton;
    RibbonGroupScrollButton* m_scrollRightButton;
    RibbonGroupList m_groupList;
    QList<QAction*> m_shortcutList;
    RibbonTab* m_associativeTab;
    QBasicTimer m_scrollTimer;
    QString m_title;
    QString m_contextTitle;
    QString m_contextGroupName;
    QColor m_contextColor;

    int m_groupsLength;
    int m_pageScrollPos;
    int m_groupScrollPos;
    int m_scrollPosTarget;
    double m_animationStep;
    int m_timerElapse;
    bool m_animation;
    int m_visibleUpdateCount;
private:
    Q_DISABLE_COPY(RibbonPagePrivate)
};

class RibbonPageVisibleAutoUpdater
{
public:
    RibbonPageVisibleAutoUpdater(RibbonPagePrivate* page)
        : m_page(page)
    {
        m_page->m_visibleUpdateCount++;
    }

    ~RibbonPageVisibleAutoUpdater()
    {
        m_page->m_visibleUpdateCount--;
    }
private:
    RibbonPagePrivate* m_page;
};

void qtn_set_page_visible(RibbonPage* page, bool visible);

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONPAGEPRIVATE_H
