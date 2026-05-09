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
#ifndef QTN_RIBBONBAR_H
#define QTN_RIBBONBAR_H

#include <QMenuBar>
#include <QMenu>

#include "QtnRibbonDef.h"

inline void initRibbonResource()
{
    Q_INIT_RESOURCE(QtnRibbonResources);
    Q_INIT_RESOURCE(QtnRibbonTranslations);
}

QTITAN_BEGIN_NAMESPACE


class RibbonBarPrivate;
class RibbonSystemButton;
class RibbonSystemMenu;
class RibbonQuickAccessBar;
class RibbonSearchBar;
class RibbonCustomizeManager;
class RibbonCustomizeDialog;

class QTITAN_EXPORT RibbonBar : public QMenuBar
{
    Q_OBJECT
    Q_ENUMS(BarPosition)
    Q_PROPERTY(BarPosition quickAccessBarPosition READ quickAccessBarPosition WRITE setQuickAccessBarPosition)
    Q_PROPERTY(BarPosition tabBarPosition READ tabBarPosition WRITE setTabBarPosition)
    Q_PROPERTY(SearchBarAppearance searchBarAppearance READ searchBarAppearance WRITE setSearchBarAppearance)
    Q_PROPERTY(QPixmap titleBackground READ titleBackground WRITE setTitleBackground)
    Q_PROPERTY(int currentPageIndex READ currentPageIndex WRITE setCurrentPageIndex NOTIFY currentPageIndexChanged)
    Q_PROPERTY(bool minimized READ isMinimized WRITE setMinimized NOTIFY minimizationChanged)
    Q_PROPERTY(bool frameThemeEnabled READ isFrameThemeEnabled WRITE setFrameThemeEnabled NOTIFY frameThemeChanged DESIGNABLE true)
    Q_PROPERTY(bool acrilycEnabled READ isAcrilycEnabled WRITE setAcrilycEnabled)
    Q_PROPERTY(bool contextualTabsVisible READ isContextualTabsVisible WRITE setContextualTabsVisible)
    Q_PROPERTY(bool titleGroupsVisible READ isTitleGroupsVisible WRITE setTitleGroupsVisible)
    Q_PROPERTY(bool backstageVisible READ isBackstageVisible)
    Q_PROPERTY(bool simplifiedMode READ simplifiedMode WRITE setSimplifiedMode NOTIFY simplifiedModeChanged)
    Q_PROPERTY(bool movableTabs READ isMovableTabs WRITE setMovableTabs)
    Q_PROPERTY(Qt::TextElideMode tabsElideMode READ tabsElideMode WRITE setTabsElideMode)
public:
    enum BarPosition
    {
        TopPosition = 1,
        BottomPosition
    };
    enum SearchBarAppearance
    {
        SearchBarCentral = 1,
        SearchBarCompact,
        SearchBarHidden
    };
public:
    explicit RibbonBar(QWidget* parent = Q_NULL);
    virtual ~RibbonBar();
	public slots:
 void addPage(RibbonPage* page);
 void addPage(QWidget* page);
public:
    RibbonPage* addPage(const QString& text);
   
    RibbonPage* insertPage(int index, const QString& text);
    void insertPage(int index, RibbonPage* page);

    void movePage(RibbonPage* page, int newIndex);
    void movePage(int index, int newIndex);

    void removePage(RibbonPage* page);
    void removePage(int index);

    void detachPage(RibbonPage* page);
    void detachPage(int index);

    void clearPages();

    RibbonPage* page(int index) const;
    int pageCount() const;
    int currentPageIndex() const;
    RibbonPage* currentPage() const;
    RibbonPageList pages() const;
    int pageIndex(RibbonPage* page) const;

    bool isKeyTipsShowing() const;
    bool keyTipsEnabled() const;
    void setKeyTipsEnable(bool enable);
    bool isKeyTipsComplement() const;
    void setKeyTipsComplement(bool complement);
    void setKeyTip(QAction* action, const QString& keyTip);

    bool isMovableTabs() const;
    void setMovableTabs(bool movable);

    Qt::TextElideMode tabsElideMode() const;
    void setTabsElideMode(Qt::TextElideMode mode);

    void setLogoPixmap(const QPixmap& pixmap, Qt::AlignmentFlag alignment);
    QPixmap logoPixmap() const;

    void setTitleBackground(const QPixmap& pixmap);
    const QPixmap& titleBackground() const;

    RibbonQuickAccessBar* quickAccessBar() const;
    RibbonSearchBar* searchBar() const;

    void setQuickAccessBarPosition(BarPosition position);
    BarPosition quickAccessBarPosition() const;

    void setSearchBarAppearance(SearchBarAppearance appearance);
    SearchBarAppearance searchBarAppearance() const;

    void setTabBarPosition(BarPosition position);
    BarPosition tabBarPosition() const;

    void minimize();
    bool isMinimized() const;
    void setMinimized(bool flag);
        
    void maximize();
    bool isMaximized() const;
    void setMaximized(bool flag);

    void setMinimizationEnabled(bool enabled);
    bool isMinimizationEnabled() const;

    QAction* simplifiedAction() const;

    bool simplifiedMode() const;
    void setSimplifiedMode(bool flag);

    bool simplifiedModeEnabled() const;
    void setSimplifiedModeEnabled(bool enabled);

    Qt::LayoutDirection expandDirection() const;
    void setExpandDirection(Qt::LayoutDirection direction);

    RibbonCustomizeManager* customizeManager();
    RibbonCustomizeDialog* customizeDialog();

    QAction* addTitleButton(const QIcon& icon, const QString& help);
    void removeTitleButton(QAction* action);

    QMenu* addMenu(const QString& text);

    using QWidget::addAction;
    QAction* addAction(const QIcon& icon, const QString& text, Qt::ToolButtonStyle style, QMenu* menu = Q_NULL);
    QAction* addAction(QAction* action, Qt::ToolButtonStyle style);
    QAction* addSystemButton(const QString& text);
    QAction* addSystemButton(const QIcon& icon, const QString& text);

    RibbonSystemButton* systemButton() const;

    bool isFrameThemeEnabled() const;
    bool isAcrilycEnabled() const;
    bool isContextualTabsVisible() const;
    bool isTitleGroupsVisible() const;

    int rowItemHeight() const;
    int rowItemCount() const;
    bool isBackstageVisible() const;
    void updateLayout();
    void beginUpdate();
    void endUpdate();

    static bool loadTranslation(const QString& country = QString()); //Format de_de, fr_fr, ru_ru
    static QString tr_compatible(const char* s, const char* c = Q_NULL);

	QWidget* getTitleBarWidget();

	void showTitleOnly(bool flag);
public:
    void setVisible(bool visible) override;
    int heightForWidth(int) const override;
    QSize sizeHint() const override;
public Q_SLOTS:
    void setCurrentPageIndex(int index);
    void showCustomizeDialog();
    void setFrameThemeEnabled(bool enabled = true);
    void setAcrilycEnabled(bool enabled);
    void setContextualTabsVisible(bool visible);
    void setTitleGroupsVisible(bool visible);
Q_SIGNALS:
    void simplifiedModeChanged(bool enabled);
    void minimizationChanged(bool minimized);
    void pageAboutToBeChanged(RibbonPage* page, bool& changed);
    void currentPageIndexChanged(int index);
    void currentPageChanged(RibbonPage* page);
    void keyTipsShowed(bool showed);
    void showRibbonContextMenu(QMenu* menu, QContextMenuEvent* event);
    void frameThemeChanged(bool enabled);
	void addRibbonPage(QWidget* page);		// 从ui文件载入RibbonPage时发送信号，使界面设计器可对其管理
protected:
    void setMinimizedFlag(bool flag);
protected:
    bool eventFilter(QObject* object, QEvent* event) override;
    bool event(QEvent* event) override;
    void paintEvent(QPaintEvent* p) override;
    void changeEvent(QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
private:
    friend class RibbonPage;
    friend class RibbonBackstageViewPrivate;
    friend class RibbonBackstageViewMenu;
    QTN_DECLARE_PRIVATE(RibbonBar)
    Q_DISABLE_COPY(RibbonBar)
};

class RibbonBarAutoUpdater
{
public:
    RibbonBarAutoUpdater(RibbonBar* ribbonBar)
        : m_ribbonBar(ribbonBar)
    {
        if (m_ribbonBar != Q_NULL)
            m_ribbonBar->beginUpdate();
    }

    ~RibbonBarAutoUpdater()
    {
        if (m_ribbonBar != Q_NULL)
            m_ribbonBar->endUpdate();
    }
private:
    RibbonBar* m_ribbonBar;
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONBAR_H


