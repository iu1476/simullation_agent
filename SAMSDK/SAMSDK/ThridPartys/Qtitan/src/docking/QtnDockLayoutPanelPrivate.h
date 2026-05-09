/****************************************************************************
**
** Qtitan Library by Developer Machines (Dock Windows and Bars component for Qt.C++)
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

#ifndef QTN_DOCKLAYOUTPANELPRIVATE_H
#define QTN_DOCKLAYOUTPANELPRIVATE_H

#include <QStyleOption>

#include "QtnDockWidgetPanelPrivate.h"
#include "QtnDockLayoutPanel.h"

QTITAN_BEGIN_NAMESPACE

class DockSplitLayoutPanelPrivate;
class DockSplitLayoutPanel : public DockLayoutPanel
{
    Q_OBJECT
public:
    explicit DockSplitLayoutPanel(DockLayoutEngine* layoutEngine);
protected:
    virtual ~DockSplitLayoutPanel();
public:
    bool isHorizontal() const;
    DockLayoutPanel* createCopyInstance() const override;
    LayoutType layoutType() const override;
    bool canDock(Qtitan::DockPanelArea area, DockPanelBase* dragPanel, bool center) override;
    void replacePanel(DockPanelBase* panelBefore, DockPanelBase* panelBase);
    void initialization(DockPanelBase* panelBase, bool horiz);
    void adjustDockingSize();
protected:
    bool beforeByPosition(const DockPanelBase* panelBase, int pos) const;
    QRect calculatePanelsRectSelf(DockPanelBase* panelBase, Qtitan::DockPanelArea panelArea, DockPanelBase* adjacent);
    void insertChildPanel(DockPanelBase* panelBase) override;
    void removeChildPanel(DockPanelBase* panelBase) override;
    void childLayoutChanged() override;
    void parentLayoutChanged() override;
    void setHorizontal(bool horiz);
protected:
    void paintEvent(QPaintEvent* event) override;
protected:
    static QRect calculatePanelsRectChild(DockPanelBase* splitter, DockPanelBase* panel, Qtitan::DockPanelArea area);
    static QRect calculatePanelsRect(bool horiz, const QList<DockPanelBase*>& lst, QRect rect, DockPanelBase* panelBase);
    static void adjustPanesLength(DockPanelManager* manager, const QList<DockPanelBase*>& lst, const QRect& rect, bool horiz, bool apply);
    static int minSize(qtnMinMaxSize& minmaxSize, bool horiz);
    static int maxSize(qtnMinMaxSize& minmaxSize, bool horiz);
protected:
    DockSplitLayoutPanel(DockSplitLayoutPanelPrivate& d);
private:
    QTN_DECLARE_EX_PRIVATE(DockSplitLayoutPanel)
    Q_DISABLE_COPY(DockSplitLayoutPanel)
    friend class DockPanelManagerPrivate;
    friend class DockWindowPrivate;
    friend class DockLayoutEngine;
};

class DockTabbedLayoutPanelPrivate;
class DockTabbedLayoutPanel : public DockLayoutPanel
{
    Q_OBJECT
public:
    explicit DockTabbedLayoutPanel(DockLayoutEngine* layoutEngine);
protected:
    virtual ~DockTabbedLayoutPanel();
public:
    Qtitan::LayoutArea tabPosition() const;
    void setTabPosition(Qtitan::LayoutArea pos);
    bool isPreserved() const;
    void setPreserved(bool preserved);
    void setActivePanel(DockWidgetPanel* panel, bool focus = true, bool update = true);
    void setPanelIndex(DockWidgetPanel* panel, int indext);
    int getPanelIndex(DockWidgetPanel* panel) const;
    DockWidgetPanel* activePanel() const;
    QString title() const;
    bool isActive() const;
    int titleHeight() const;
    virtual bool isTitleVisible() const;
    void adjustDockingSize();
public:
    void initialization(DockWidgetPanel* panel);
    DockLayoutPanel* createCopyInstance() const override;
    LayoutType layoutType() const override;
    bool canDock(Qtitan::DockPanelArea area, DockPanelBase* dragPanel, bool center) override;
    virtual bool isTabsVisible() const;
    virtual bool canDock(QRect& rcClient, const QPoint& pt) const;
protected:
    void rebuildTabs();
    int currentIndexTab() const;
protected:
    void focusChanged(QWidget* oldWidget, QWidget* newWidget) override;
    void insertChildPanel(DockPanelBase* panelBase) override;
    void removeChildPanel(DockPanelBase* panelBase) override;
    void childLayoutChanged() override;
    void parentLayoutChanged() override;
    void updatePanelProperties(DockWidgetPanel* widgetPanel) override;

    void setVisibleTitle(bool visible);
    void showDockPanel(DockWidgetPanel* panel, bool focus);
protected:
    DockTabbedLayoutPanel(DockTabbedLayoutPanelPrivate& dd);
protected:
    virtual void paintEvent(QPaintEvent* event);
    virtual void focusInEvent(QFocusEvent* event);
    virtual void focusOutEvent(QFocusEvent* event);
private:
    QTN_DECLARE_EX_PRIVATE(DockTabbedLayoutPanel)
    Q_DISABLE_COPY(DockTabbedLayoutPanel)
    friend class DockWindowPrivate;
    friend class DockPanelManager;
    friend class DockLayoutEngine;
    friend class DockPanelManagerPrivate;
};

class DockAutoHideWindow;
class DockAutoHideLayoutPanelPrivate;
class DockAutoHideLayoutPanel : public DockLayoutPanel
{
    Q_OBJECT
public:
    explicit DockAutoHideLayoutPanel(DockLayoutEngine* layoutEngine);
    ~DockAutoHideLayoutPanel() override;
    Qtitan::LayoutArea layoutArea() const;
    void setLayoutArea(Qtitan::LayoutArea area);
    LayoutType layoutType() const override;
    bool canDock(Qtitan::DockPanelArea area, DockPanelBase* dragPanel, bool center) override;
    void closeAutoHideWindow(bool animated = false);
    void closeActiveWindows();
    void showDockPanel(DockWidgetPanel* panel, bool focus = true);
    int dockHeight() const;
    void updateWindowGeometry();
    DockAutoHideWindow* autoHideWindow();
protected:
    QRect setPanelGeometryEx(const QRect& rect);
    void updatePanelProperties(DockWidgetPanel* widgetPanel) override;
    void insertChildPanel(DockPanelBase* panelBase) override;
    void removeChildPanel(DockPanelBase* panelBase) override;
    void childLayoutChanged() override;
    void focusChanged(QWidget* oldWidget, QWidget* newWidget) override;
    void updateGeometryTabBar(const QRect& rcClient);
    void rebuildTabs();
protected:
    void paintEvent(QPaintEvent* event) override;
private:
    void setAutoHideWindow(DockAutoHideWindow* window);
    QTN_DECLARE_EX_PRIVATE(DockAutoHideLayoutPanel)
    Q_DISABLE_COPY(DockAutoHideLayoutPanel)
    friend class DockLayoutEngine;
    friend class DockAutoHideWindow;
    friend class DockPanelManagerPrivate;
};


QTITAN_END_NAMESPACE

#endif // QTN_DOCKLAYOUTPANELPRIVATE_H

