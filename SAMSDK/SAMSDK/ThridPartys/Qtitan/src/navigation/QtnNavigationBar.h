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
#ifndef QTN_NAVIGATIONBAR_H
#define QTN_NAVIGATIONBAR_H

#include <QToolBar>
#include <QToolButton>
#include <QLineEdit>
#include <QBasicTimer>
#include <QStatusBar>

#include "QtitanDef.h"
#include "QtnNavigationDef.h"
#include "QtnNavigationMaterialWidget.h"
#include "QtnSegoeMDL2Assets.h"

QTITAN_BEGIN_NAMESPACE

class NavigationToolButton;
class NavigationBar;
class NavigationOptions;
class NavigationMainMenu;
class NavigationSidePane;
class NavigationToolButtonPopup;
class NavigationBarOverflowMenuButton;

class QTITAN_EXPORT NavigationButton : public QAbstractButton
{
public:
    NavigationButton(QWidget* parent);
protected:
    void paintLight(QPainter* painter, bool paintBackground = true, const QRect& rect = QRect());
    void paintFocus(QPainter* painter);
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *event) override;
    void focusInEvent(QFocusEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
    void enterEvent(QEnterEvent* event) override;
#else
    void enterEvent(QEvent* event) override;
#endif
    void leaveEvent(QEvent *event) override;
    bool event(QEvent *event) override;
    bool hasKeyFocus() const;
private:
    bool m_keyFocus;
};

class QTITAN_EXPORT NavigationItem : public NavigationButton
{
    Q_OBJECT
public:
    explicit NavigationItem(QWidget* parent, const QIcon& icon, const QString& text);
    void setSymbolIconCode(ushort code);
    ushort symbolIconCode() const;
    void setSymbolIcon(SegoeMDL2Font::IconSymbol symbol);
    const QString& description() const;
    void setDescription(const QString& brief, const QString& description);
    QAction* defaultAction() const;
    void setDefaultAction(QAction* action);
protected:
    void showEvent(QShowEvent* event) override;
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
    void enterEvent(QEnterEvent* event) override;
#else
    void enterEvent(QEvent* event) override;
#endif
    void leaveEvent(QEvent *event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    virtual void actionChanged();
    void nextCheckState() override;
    virtual QIcon actualIcon() const;
    QString actualText() const;
    virtual void acceptClick();
    bool isSeparator() const;
    bool isCheckable() const;
    bool isChecked() const;
protected:
    virtual void updateToolTip();
    void updateFocusPolicy();
    QString m_brief;
    QString m_description;
    QAction* m_defaultAction;
private:
    Q_DISABLE_COPY(NavigationItem)
};

class QTITAN_EXPORT NavigationToolButton : public NavigationItem
{
    Q_OBJECT
public:
    friend class NavigationBar;
    explicit NavigationToolButton(NavigationBar* navigationBar = Q_NULL);
    ~NavigationToolButton() override;
    void setNavigationBar(NavigationBar* navigationBar);
    NavigationBar* navigationBar() const;
    void setAlignment(Qt::Alignment alignment);
    Qt::Alignment alignment() const;
    void setMenu(QWidget* widget);
    QWidget* menu() const;
    Qt::ToolButtonStyle buttonStyle() const;
    void setButtonStyle(Qt::ToolButtonStyle style);
protected:
    void actionChanged() override;
    virtual void layoutSizeChanged();
    void updateIcon();
    virtual void updateLayout();
    virtual void updatePopupLayout();
    void setMenuVisible(bool visible);
    bool isMenuVisible() const;
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    bool hitButton(const QPoint& pos) const override;
    QSize sizeHint() const override;
    void acceptClick() override;
    void splitButtonClick();
    bool isSplitButton() const;
    bool isSplitButtonChecked() const;
    QSize calcIconSize(Qtitan::ExpandingMode mode, Qt::Orientation orientation) const;
    virtual QSize calcContentSize(Qtitan::ExpandingMode mode, Qt::Orientation orientation) const;
    QSize calcIconAndContentSize(Qtitan::ExpandingMode mode, Qt::Orientation orientation) const;
    QSize calcSizeHint(Qtitan::ExpandingMode mode, Qt::Orientation _orientation, bool splitButtonEnabled) const;
    QRect buttonRect() const;
    QRect splitButtonRect() const;
    QBrush getBackgroundBrush() const;
    QBrush getCheckedBackgroundBrush() const;
    void updateToolTip() override;
    Qt::Orientation orientation() const;
    Qtitan::LayoutArea layoutArea() const;
    void paintContent(QPainter* painter, const QRect& rect, Qtitan::ExpandingMode mode, Qt::Orientation orientation, bool underMouse);
    void paintPopupContent(QPainter* painter, const QRect& rect);
    void showContentInPopup();
    NavigationToolButtonPopup* buttonPopup() const;
protected:
    void setExpandingMode(Qtitan::ExpandingMode mode);
    Qtitan::ExpandingMode getExpandingMode() const;
    bool canReduce() const;
    bool canExpand() const;
    void expand();
    void reduce();
    virtual bool isPopupMode() const;
    virtual bool isPopupModeSupported() const;
    Qtitan::ExpandingMode contentExpandingMode() const;
    bool isActionVisible() const;
private:
    int heightHint() const;
    NavigationBar* m_navigationBar;
    Qt::ToolButtonStyle m_buttonStyle;
    
    QImage m_separator;
    QImage m_splitter;
    QImage m_arrowOn;
    QImage m_arrowOff;

    Qtitan::ExpandingMode m_expandingMode;
    Qt::Alignment m_alignment;
    QWidget* m_menuWidget;
    bool m_buttonOver;
    bool m_splitButtonOver;
    NavigationToolButtonPopup* m_buttonPopup;
private Q_SLOTS:
    void menuVisibleChanged(bool visible);
private:
    friend class NavigationToolButtonPopup;
    Q_DISABLE_COPY(NavigationToolButton)
};

class QTITAN_EXPORT NavigationSearchWidget : public QLineEdit
{
    Q_OBJECT
public:
    explicit NavigationSearchWidget(QWidget *parent = Q_NULL);
private:
    Q_DISABLE_COPY(NavigationSearchWidget)
};

class QTITAN_EXPORT NavigationWidgetButton : public NavigationToolButton
{
    Q_OBJECT
public:
    explicit NavigationWidgetButton(NavigationBar* navigationBar = Q_NULL);
    QWidget* widget() const;
    void setWidget(QWidget* widget);
protected:
    QSize sizeHint() const override;
    QSize calcContentSize(Qtitan::ExpandingMode mode, Qt::Orientation orientation) const override;
    void updateLayout() override;
    void updatePopupLayout() override;
    void layoutSizeChanged() override;
    bool isPopupMode() const override;
    bool isPopupModeSupported() const override;
private:
    QWidget* m_widget;
private:
    Q_DISABLE_COPY(NavigationWidgetButton)
};

class QTITAN_EXPORT NavigationBar : public QWidget
{
    Q_OBJECT
    Q_ENUMS(OverflowMode)
    Q_PROPERTY(OverflowMode overflowMode READ overflowMode WRITE setOverflowMode)
public:
    enum NavigationIcon
    {
        Shelf,
        Home,
        MRU,
        New,
        Delete,
        Settings,
        Question,
        Help
    };
    enum OverflowMode
    {
        Popup,
        Menu
    };
    explicit NavigationBar(QWidget* parent = Q_NULL);
    ~NavigationBar() override;
    OverflowMode overflowMode() const;
    void setOverflowMode(OverflowMode mode);
private:
    void init();
public:
    using QWidget::addAction;
    QAction* addSystemButton(const QString& text = QString());
    QAction* addLogoButton(const QIcon& icon);
    QAction* addMainMenuButton(NavigationMainMenu* mainMenu = Q_NULL);
    QAction* addHelpButton(NavigationSidePane* pane = Q_NULL);

    QAction* addAction(NavigationIcon icon, const QString& text = QString(), QWidget* menu = Q_NULL);
    QAction* addAction(const QIcon& icon, const QString& text = QString(), QWidget* menu = Q_NULL);
    QAction* addAction(QAction* action, Qt::ToolButtonStyle style, QWidget* menu = Q_NULL);
    QAction* addWidget(QWidget* widget, const QIcon& icon = QIcon());

    QAction* addSeparator();
    QSize sizeHint() const override;
    void clear();
    void addButton(NavigationToolButton* button);
    void removeButton(NavigationToolButton* button);
    void removeButtonByIndex(int index);
    int buttonCount() const;
    NavigationToolButton* buttonByIndex(int index) const;
    NavigationToolButton* buttonByAction(QAction* action) const;
    static QIcon createIcon(NavigationIcon icon);
protected:
    void showEvent(QShowEvent* event) override;
    void moveEvent(QMoveEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void paintEvent(QPaintEvent* event) override;
    void actionEvent(QActionEvent* event) override;
    void changeEvent(QEvent* event) override;
    bool eventFilter(QObject* object, QEvent* event) override;
    Qt::Orientation orientation() const;
private:
    Qtitan::ExpandingMode getMinButtonSize() const;
    Qtitan::ExpandingMode getMaxButtonSize() const;
    bool canReduce() const;
    bool collapseButtons(int& offset, int actualLength, Qtitan::ExpandingMode mode);
    bool expandButtons(int& offset, int actualLength, Qtitan::ExpandingMode size);
    int calculateButtonsLength() const;
    void adjust();
    QRect viewRect() const;
    QRect overflowButtonRect() const;
    QSize calcSizeHint(NavigationToolButton* button) const;
    void updateLayout();
    void updateMenuGeometry();
    QRect calcMenuRect();
    void setCurrentMenu(QWidget* menu);
    QWidget* currentMenu() const;
    void parentChanged();
private:
    NavigationBarOverflowMenuButton* m_overflowButton;
    QList<NavigationToolButton *> m_buttons;
    QWidget* m_oldParent;
    QAction* m_systemButtonAction;
    QAction* m_helpButtonAction;
    int m_systemSplitterIndent;
    int m_helpSplitterIndent;
    QWidget* m_currentMenu;
    int m_leftPanelWidth;
    int m_rightPanelWidth;
private:
    friend class NavigationMenu;
    friend class NavigationToolButton;
    Q_DISABLE_COPY(NavigationBar)
};


#if 0
class QTITAN_EXPORT NavigationToolTip : public QFrame
{
    Q_OBJECT
public:
    explicit NavigationToolTip();
    virtual ~NavigationToolTip();
    static void showToolTip(QWidget* widget, const QString& text);
protected:
    virtual void timerEvent(QTimerEvent* event);
private:
    QBasicTimer m_hideTimer, m_expireTimer;
    QString m_text;
    static NavigationToolTip* m_instance;
private:
    Q_DISABLE_COPY(NavigationToolTip)
};
#endif

QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATIONBAR_H


