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
#ifndef QTN_RIBBONCUSTOMIZEMANAGERPRIVATE_H
#define QTN_RIBBONCUSTOMIZEMANAGERPRIVATE_H

#include <QMap>
#include <QSet>
#include <QList>
#include <QAction>
#include <QToolBar>
#include "QtnRibbonCustomizeManager.h"

QTITAN_BEGIN_NAMESPACE

typedef QList<QAction*> ActionList;

#define UserNameID     1000  // first user name id
#define MaxUserNameID  65535 // last user name id

#define __qtn_Widget_Custom       "WidgetCustom"
#define __qtn_Widget_Copy         "WidgetCopy"
#define __qtn_Action_Invisible    "__qtn_Action_Invisible"

class RibbonBar;
class RibbonPage;
class RibbonGroup;

class CustomizeEngine: public QObject
{
    Q_OBJECT
public:
    explicit CustomizeEngine(QObject* parent);
    virtual ~CustomizeEngine();
public:
    QString categoryAllActions() const;
    QList<QAction*> actionsAll() const;

    QList<QAction*> actionsByCategory(const QString& category) const;
    virtual QStringList categories() const;

    void addAction(QAction* action, const QString& id = QString());
    void removeAction(QAction* action);
    QAction* findAction(const QString& id) const;
    QString getActionId(QAction* action) const;
    void addToCategory(const QString& category, QAction* action);
    void removeFromCategory(const QString& category, QAction* action);
    void addAllActionsCategory(const QString& category);

    virtual void saveState(IXmlStreamWriter* xmlwriter) const = 0;
    virtual bool restoreState(IXmlStreamReader* xmlreader) = 0;
protected:
    QString generateUniqueNameIdentifier(int hint = -1);
    QString generateUniqueNameIdentifierGroup(int hint = -1);
    QString generateUniqueNameIdentifierPage(int hint = -1);
protected Q_SLOTS:
    virtual void actionDestroyed();
protected:
    QSet<int> m_setUniqueIdentifier;
    QSet<int> m_setUniqueIdentifierGroup;
    QSet<int> m_setUniqueIdentifierPage;

    QString m_categoryAllName;
    QMap<QString, ActionList> m_categoryActions;
    QHash<QString, QAction*> m_actionsAll;
private:
    Q_DISABLE_COPY(CustomizeEngine)
};

class ToolBarCustomizeEngine : public CustomizeEngine
{
public:
    explicit ToolBarCustomizeEngine(QObject* parent);
    virtual ~ToolBarCustomizeEngine();
public:
    QList<QAction*> actions(QToolBar* toolBar) const;
    QToolBar* findDefaultToolBar(const QString& objectName) const;
    QMap< QToolBar*, ActionList> defaultToolBars() const;

    void addDefaultToolBar(QToolBar* toolBar);

    QList<QToolBar *> toolBarsByCategory(const QString& category) const;
    void addToCategory(const QString& category, QToolBar* bar); 

    void saveStateQuickAccessBar(IXmlStreamWriter* xmlwriter) const;
    bool restoreStateQuickAccessBar(IXmlStreamReader* xmlreader);

    void saveState(IXmlStreamWriter* xmlwriter) const;
    bool restoreState(IXmlStreamReader* xmlreader);
protected:
    void setToolBar(QToolBar* toolBar, const ActionList& actions, const ActionList& hiddenActions = ActionList());
protected:
    QMap<QToolBar*, QString> m_barToCategory;
    QMap<QToolBar*, ActionList> m_defaultToolBars;
    QMap<QToolBar*, ActionList> m_regularToolBars;
private:
    Q_DISABLE_COPY(ToolBarCustomizeEngine)
};

#if 0
struct RibonPageInfo
{
    RibbonPage* page;
    bool visible;
};
#endif

class RibbonBarCustomizeEngine : public ToolBarCustomizeEngine
{
public:
    explicit RibbonBarCustomizeEngine(QObject* parent, RibbonBar* ribbonBar);
    virtual ~RibbonBarCustomizeEngine();
public:
    QString pageId(RibbonPage* page) const;
    void setPageId(RibbonPage* page, const QString& id = QString());

    QString groupId(RibbonGroup* group) const;
    void setGroupId(RibbonGroup* group, const QString& id = QString());

    void addToCategory(const QString& category, QAction* act);
    void removeFromCategory(const QString& category, QAction* action);

    RibbonPageList pagesByCategory(const QString& category) const;
    void addToCategory(const QString& category, RibbonPage* page);

    RibbonGroupList groupsByCategory(const QString& category) const;
    void addToCategory(const QString& category, RibbonGroup* group);

    RibbonGroupList pageDefaultGroups(RibbonPage* page) const;
    RibbonPageList defaultHiddenPages() const;
    RibbonPageList editHiddenPages() const;

    const QMap< RibbonPage*, QString >& defaultPageNames() const;
    QString defaultPageName(RibbonPage* page) const;

    RibbonGroupList regularGroups(RibbonPage* page) const;
    const QMap<RibbonPage*, RibbonGroupList>& defaultPageGroups() const;
    const QMap<RibbonGroup*, QString>& defaultGroupNames() const;
    QString defaultGroupName(RibbonGroup* group) const;

    const RibbonPageList& defaultPages() const;

    void addDefaultPages();
    void addDefaultGroups(RibbonPage* page);
    void addNonContextCategories();

    void setQuickAccessBar();
    void setRibbonBar();
    void setRibbonGroups();
    void updateRibbonBar();
    void deleteFreeGroups();
    void deleteFreePages();

    void saveStateGroup(IXmlStreamWriter* xmlwriter, RibbonPage* page) const;
    bool restoreStateGroup(IXmlStreamReader* xmlreader, RibbonPage* page);

    void saveStatePage(IXmlStreamWriter* xmlwriter) const;
    bool restoreStatePage(IXmlStreamReader* xmlreader);

    void saveStateRibbonBar(IXmlStreamWriter* xmlwriter) const;
    bool restoreStateRibbonBar(IXmlStreamReader* xmlreader);

    void saveState(IXmlStreamWriter* xmlwriter) const;
    bool restoreState(IXmlStreamReader* xmlreader);
protected:
    RibbonBar* m_ribbonBar;

    QMap<RibbonPage *, QString> m_pageToCategory;
    QMap<RibbonGroup *, QString> m_groupToCategory;

    RibbonPageList m_defaultPages;
    RibbonPageList m_defaultHiddenPages;
    RibbonPageList m_pages;
    RibbonPageList m_hiddenPages;
    QMap<QString, RibbonPage*> m_pageIds;
    QMap<QString, RibbonGroup*> m_groupsIds;

    QMap<RibbonPage *, QString> m_defaultPagesName;
    QMap<RibbonPage *, RibbonGroupList> m_defaultPageGroups;
    QMap<RibbonGroup *, QString> m_defaultNameGroups;

    QMap<RibbonPage*, QString> m_regularPagesName;
    QMap<RibbonPage *, RibbonGroupList> m_regularPageGroups;
    QMap<RibbonGroup *, QString> m_regularNameGroups;
    QMap< RibbonGroup*, ActionList> m_regularGroupsActions;
private:
    friend class RibbonCustomizeManager;
    Q_DISABLE_COPY(RibbonBarCustomizeEngine)
};

class RibbonCustomizeManagerPrivate : public QObject
{
public:
    QTN_DECLARE_PUBLIC(RibbonCustomizeManager)
public:
    explicit RibbonCustomizeManagerPrivate();
    virtual ~RibbonCustomizeManagerPrivate();
public:
    void init(RibbonBar* ribbonBar);
public:
    bool m_editMode;
    RibbonBar* m_ribbonBar;
    RibbonBarCustomizeEngine* m_customizeEngine;
private:
    Q_DISABLE_COPY(RibbonCustomizeManagerPrivate)
};

class ActionGroupCustomization : public QObject
{
    Q_OBJECT
public:
    class MenuAction : public QAction
    {
    public:
        MenuAction(QObject* p, QAction* source)
            : QAction(source->text(), p)
            , m_source(source)
        {
            setCheckable(true);
        }
        static QAction* getSource(QAction* customizationMenuAction) {
            if (MenuAction* menuAction = static_cast<MenuAction*>(customizationMenuAction))
                return menuAction->m_source;
            Q_ASSERT(false);
            return Q_NULL;

        }
    private:
        QAction* m_source;
    };

    explicit ActionGroupCustomization(QWidget* widget);
    ~ActionGroupCustomization() override;
    void add(QAction* action);
    void remove(QAction* action);
    bool exists(QAction* action) const;
    void clear();
    QAction* findBeforeAction(QAction* action) const;
    bool isActionVisible(QAction* action) const;
    void setActionVisible(QAction* action, bool visible);
    void fillMenu(QMenu* menu);
    void beginUpdate();
    void endUpdate();
    bool isUpdating() const;
    QMenu* customizeMenu() const {
        return m_menu;
    }
    void setActions(const ActionList& actions, const ActionList& hiddenActions);
    ActionList actions() const;
Q_SIGNALS:
    void showCustomizeMenu(QMenu* menu);
private Q_SLOTS:
    void actionTriggered(bool checked = false);
    void aboutToShowCustomizeMenu();
    void aboutToHideCustomizeMenu();
    void actionDestroyed();
private:
    struct Item {
        QAction* action;
        QAction* customizationMenuAction;
    };
    void updateSeparators();
    ActionGroupCustomization::Item createItem(QAction* action);
    void freeItem(ActionGroupCustomization::Item* item);
    QWidget* m_widget;
    QVector<Item> m_items;
    bool m_updating;
    QMenu* m_menu;
};


QTITAN_END_NAMESPACE

#endif // QTN_RIBBONCUSTOMIZEMANAGERPRIVATE_H
