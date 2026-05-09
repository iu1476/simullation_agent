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
#ifndef QTN_RIBBONSEARCHBARPRIVATE_H
#define QTN_RIBBONSEARCHBARPRIVATE_H

#include <QLineEdit>
#include <QVariantAnimation>
#include <QKeyEvent>
#include <QActionGroup>

#include "QtnPopupMenu.h"
#include "QtnRibbonSearchBar.h"
#include "QtnRibbonGroup.h"

QTITAN_BEGIN_NAMESPACE

class RibbonSearchBarPopup;
typedef QMap<QString, QList<QAction*>> ActionSearchIndex;

class RibbonSearchBarPrivate: public QObject
{
public:
    QTN_DECLARE_PUBLIC(RibbonSearchBar)
    explicit RibbonSearchBarPrivate();
    ~RibbonSearchBarPrivate() override;
    void init(RibbonBar* ribbonBar);
    void showPopup(const QString& text);
private:
    void updateGeometry(bool animated);
    void buildIndex();
    QList<QAction*> findActions(const QString& text);
    RibbonBar* m_ribbonBar;
    RibbonSearchBarPopup* m_popup;
    bool m_compact;
    bool m_showPopupNeeded;
    bool m_helpEnabled;
    QString m_helpText;
    int m_maxSearchItemCount;
    QVariantAnimation* m_animation;
    QList<QAction*> m_suggestedActions;
    QAction* m_actionsSep;
    QAction* m_helpSep;
    QAction* m_suggestedSep;
    QAction* m_helpAction;
    QIcon m_icon;
    ActionSearchIndex m_searchIndex;
};

class RibbonSearchBarPopup : public PopupMenu
{
public:
    RibbonSearchBarPopup(RibbonSearchBar* searchBar);
    ~RibbonSearchBarPopup() override;
    QSize sizeHint() const override;
    void setUpdateActions(bool updateActions);
protected:
    bool event(QEvent* e) override;
    void paintEvent(QPaintEvent* e) override;
private:
    RibbonSearchBar* m_searchBar;
    bool m_updateActions;
};

QTITAN_END_NAMESPACE

#endif //QTN_RIBBONSEARCHBARPRIVATE_H


