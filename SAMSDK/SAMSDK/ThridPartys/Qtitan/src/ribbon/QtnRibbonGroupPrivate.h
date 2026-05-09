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
#ifndef QTN_RIBBONGROUPPRIVATE_H
#define QTN_RIBBONGROUPPRIVATE_H

#include <QIcon>
#include "QtnRibbonGroup.h"
#include "QtnRibbonControls.h"
#include "QtnStyleOption.h"
#include "QtnStyleHelperPrivate.h"
#include "QtitanDef.h"

class QAction;

QTITAN_BEGIN_NAMESPACE

class RibbonGroupOption;
class RibbonGroupScrollButton;
class RibbonControl;
class RibbonGroupPopup;

class RibbonGroupPrivate : public QObject
{
    Q_OBJECT
    QTN_DECLARE_PUBLIC(RibbonGroup)
public:
    explicit RibbonGroupPrivate();
    virtual ~RibbonGroupPrivate();
    inline static RibbonGroupPrivate* _get(RibbonGroup* group);
    RibbonPage* parentPage() const;
public:
    void init();
    void clear(bool deleteControls);
    void enableGroupScroll(bool scrollLeft, bool scrollRight);
    void showGroupScroll();

    void initStyleOption(RibbonGroupStyleOption& opt) const;
    int calcMinimumWidth(RibbonControlSizeDefinition::GroupSize size) const;
    int arrangeRowContent(QList<RibbonControl *>& row, int leftOffset, int topOffset, int rowItemHeight, int rowItemCount, QWidget* parent) const;
    void reposition(const QRect& rect);
    void updateOptionButtonLayout(QWidget* parent);
    QSize updateControlsLayout(QWidget* parent, int leftOffset = 0, int topOffset = 0);
    bool adjustCurrentSize(bool expand);
    void updateLayoutParent();
    QSize sizeHint() const;
    QSize contentSizeHint() const;
    void setReductionSize(RibbonControlSizeDefinition::GroupSize size);
    RibbonControlSizeDefinition::GroupSize reductionSize() const;
    void reduce();
    bool canReduce();
    void expand();
    bool canExpand();
    RibbonGroupPopup* groupPopup();
    QWidget* parentForControls();
    QList<RibbonControl*> controlsOrdered() const;
    bool hasOverflowContent() const;
    static bool visualIndexLessThan(RibbonControl* first, RibbonControl* second);
    static int calcGroupTitleHeight(const QFont& titleFont);
    void showPopupMenu();
public Q_SLOTS:
    void pressLeftScrollButton();
    void pressRightScrollButton();
public:
    RibbonGroupOption* m_optionButton;
    RibbonGroupScrollButton* m_buttonScrollLeft;    // Button to draw left scroll
    RibbonGroupScrollButton* m_buttonScrollRight;   // Button to draw right scroll
    RibbonGroupPopup* m_groupPopup;
    RibbonToolBarControl* m_toolBar;

    QList<RibbonControl*> m_controls;
    RibbonControlSizeDefinition::GroupSize m_currentSize;
    Qt::Alignment m_contentAlignment;
    Qt::Alignment m_controlsAlignment;
    int m_spacing;
    bool m_butOptionVisible;
    bool m_hasOverflowContent;
    QSize m_contentSizeHint;
    QAction* m_actOption;
    QString m_title;
    QFont m_titleFont;
    QColor m_titleColor;
    QIcon m_icon;
    int m_pageScrollPos;
    int m_groupScrollPos;  // Scroll position
    Qt::TextElideMode m_titleElideMode;
    RibbonControlSizeDefinition::GroupSizes m_sizeDefinition;
    RibbonControlSizeDefinition::GroupSizes m_customSizeDefinition;
private:
    Q_DISABLE_COPY(RibbonGroupPrivate)
};

inline RibbonGroupPrivate* RibbonGroupPrivate::_get(RibbonGroup* group) { return &group->qtn_d(); }

inline bool qtn_reduce_size(const RibbonControlSizeDefinition::GroupSizes& supported,
    RibbonControlSizeDefinition::GroupSize& size, bool simplified)
{
    RibbonControlSizeDefinition::GroupSize result = size;
    switch (size)
    {
    case RibbonControlSizeDefinition::GroupLarge:
        result = RibbonControlSizeDefinition::GroupMedium;
        break;
    case RibbonControlSizeDefinition::GroupMedium:
        result = RibbonControlSizeDefinition::GroupSmall;
        break;
    case RibbonControlSizeDefinition::GroupSmall:
        result = RibbonControlSizeDefinition::GroupPopup;
        break;
    case RibbonControlSizeDefinition::GroupPopup:
        if (!simplified)
            return false;
        result = RibbonControlSizeDefinition::GroupSimplified;
        break;
    case RibbonControlSizeDefinition::GroupSimplified:
        result = RibbonControlSizeDefinition::GroupSimplifiedOverflow;
        break;
    default:
        return false;
        break;
    }
    if (supported != RibbonControlSizeDefinition::GroupSizes() && !supported.testFlag(result))
        return qtn_reduce_size(supported, result, simplified);
    size = result;
    return true;
}

inline bool qtn_expand_size(const RibbonControlSizeDefinition::GroupSizes& supported,
    RibbonControlSizeDefinition::GroupSize& size, bool simplified)
{
    RibbonControlSizeDefinition::GroupSize result = size;
    switch (size)
    {
    case RibbonControlSizeDefinition::GroupSimplifiedOverflow:
        result = RibbonControlSizeDefinition::GroupSimplified;
        break;
    case RibbonControlSizeDefinition::GroupSimplified:
        if (simplified)
            return false;
        result = RibbonControlSizeDefinition::GroupPopup;
        break;
    case RibbonControlSizeDefinition::GroupPopup:
        result = RibbonControlSizeDefinition::GroupSmall;
        break;
    case RibbonControlSizeDefinition::GroupSmall:
        result = RibbonControlSizeDefinition::GroupMedium;
        break;
    case RibbonControlSizeDefinition::GroupMedium:
        result = RibbonControlSizeDefinition::GroupLarge;
        break;
    default:
        return false;
        break;
    }
    if (supported != RibbonControlSizeDefinition::GroupSizes() && !supported.testFlag(result))
        return qtn_expand_size(supported, result, simplified);
    size = result;
    return true;
}

inline RibbonControlSizeDefinition::GroupSize qtn_get_groupsize(RibbonControlSizeDefinition::GroupSize& size, const RibbonGroup* group)
{
    const bool simplified = group != Q_NULL && group->ribbonBar() != Q_NULL && group->ribbonBar()->simplifiedMode();
    if (simplified && size < RibbonControlSizeDefinition::GroupSimplified)
        size = RibbonControlSizeDefinition::GroupSimplified;
    if (!simplified && size > RibbonControlSizeDefinition::GroupPopup)
        size = RibbonControlSizeDefinition::GroupLarge;
    return size;
}

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONGROUPPRIVATE_H


