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
#ifndef QTN_RIBBONSYSTEMMENUPRIVATE_H
#define QTN_RIBBONSYSTEMMENUPRIVATE_H

#include "QtnRibbonSystemMenu.h"
#include "QtnScrollWidgetBar.h"
#include "QtnPopupMenuPrivate.h"

QTITAN_BEGIN_NAMESPACE

class RibbonSystemButtonPrivate : public QObject
{
public:
    QTN_DECLARE_PUBLIC(RibbonSystemButton)
public:
    explicit RibbonSystemButtonPrivate()
        : m_ribbonBar(Q_NULL), m_backstageWidget(Q_NULL) {}
public:
    void updateExtension();
public:
    RibbonBar* m_ribbonBar;
    QWidget* m_backstageWidget;
};

class RibbonSystemMenuButton : public QToolButton
{
    Q_OBJECT
public:
    RibbonSystemMenuButton(QWidget* parent);
    ~RibbonSystemMenuButton() override;
protected:
    bool event(QEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
private:
    Q_DISABLE_COPY(RibbonSystemMenuButton);
};

class RibbonSystemMenuPrivate : public PopupMenuPrivate
{
    QTN_DECLARE_EX_PUBLIC(RibbonSystemMenu)
public:
    explicit RibbonSystemMenuPrivate();
    void updateMargins();
    int ribbonBarItemHeight() const;
public:
    RibbonBar* m_ribbonBar;
    QList<RibbonSystemMenuButton*> m_systemButtonList;
    QList<QWidget*> m_pageList;
private:
    Q_DISABLE_COPY(RibbonSystemMenuPrivate)
};

class RibbonPageSystemRecentFileListPrivate : public QObject
{
public:
    QTN_DECLARE_PUBLIC(RibbonPageSystemRecentFileList)
public:
    explicit RibbonPageSystemRecentFileListPrivate();
    void initStyleOption(QStyleOptionMenuItem *option, const QAction *action) const;
    QAction* actionAt(const QPoint& p) const;
    QRect actionRect(QAction* act) const;
    void setCurrentAction(QAction* currentAction);
    void activateAction(QAction* action, QAction::ActionEvent action_e, bool self = true);
public:
    void updateActionRects();
    bool m_itemsDirty;
    bool m_mouseDown;
    QAction* m_currentAction;
    QList<QAction*> m_recentFileActs; // contents of the MRU list 
    int m_totalHeight;

    bool m_hasCheckableItems;
    QVector<QRect> m_actionRects;
};

class RibbonPageSystemPopupPrivate : public PopupMenuPrivate
{
    QTN_DECLARE_EX_PUBLIC(RibbonPageSystemPopup)
public:
    explicit RibbonPageSystemPopupPrivate() {}
    void updateMargins();
    QSize captionSize() const;
    void initGeometry();
public:
    QString m_caption;
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONSYSTEMMENUPRIVATE_H
