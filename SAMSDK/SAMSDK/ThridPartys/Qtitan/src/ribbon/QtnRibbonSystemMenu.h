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
#ifndef QTN_RIBBONSYSTEMMENU_H
#define QTN_RIBBONSYSTEMMENU_H

#include "QtnPopupMenu.h"
#include <QToolButton>

#include "QtitanDef.h"
#include "QtnRibbonBar.h"

QTITAN_BEGIN_NAMESPACE

class SystemToolButtonStyleOption;
class RibbonBackstageView;
class RibbonSystemButtonPrivate;
class RibbonSystemMenu;
class QTITAN_EXPORT RibbonSystemButton : public QToolButton
{
    Q_OBJECT
public:
    RibbonSystemButton(RibbonBar* ribbonBar);
    RibbonSystemButton(QWidget* parent);
    ~RibbonSystemButton() override;
    RibbonBar* ribbonBar() const;
    RibbonBackstageView* backstage() const;
    void setBackstage(RibbonBackstageView* backstage);

    QColor backgroundColor() const;
    void setBackgroundColor(const QColor& color);

    RibbonSystemMenu* systemMenu() const;
    void setSystemMenu(RibbonSystemMenu* menu);

    void initButtonStyleOption(SystemToolButtonStyleOption* option) const;
    QSize sizeHint() const override;
protected:
    bool event(QEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
private:
    friend class RibbonSystemMenu;
    Q_DISABLE_COPY(RibbonSystemButton)
    QTN_DECLARE_PRIVATE(RibbonSystemButton)
};

class RibbonPageSystemRecentFileList;
class RibbonPageSystemPopup;
class RibbonFrameMenuStyleOption;
class RibbonSystemMenuPrivate;

class QTITAN_EXPORT RibbonSystemMenu : public PopupMenu
{
    Q_OBJECT
public:
    explicit RibbonSystemMenu(RibbonBar* ribbonBar);
    ~RibbonSystemMenu() override;
    RibbonBar* ribbonBar() const;
    QAction* addPopupBarAction(const QString& text);
    void addPopupBarAction(QAction* action, Qt::ToolButtonStyle style = Qt::ToolButtonTextOnly);
    RibbonPageSystemRecentFileList* addPageRecentFile(const QString& caption);
    RibbonPageSystemPopup* addPageSystemPopup(const QString& caption, QAction* defaultAction, bool splitAction);
    void setVisible(bool visible) override;
    QSize sizeHint() const override;
    void updateLayout() override;
protected:
    void initFrameMenuStyleOption(RibbonFrameMenuStyleOption* option) const;

    void paintEvent(QPaintEvent* event) override;
    void paintMenuItem(QPainter* painter, QStyleOptionMenuItem* option) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void changeEvent(QEvent* event) override;
private:
    friend class RibbonPageSystemPopup;
    friend class RibbonPageSystemPopupPrivate;
    friend class RibbonPageSystemRecentFileList;
    Q_DISABLE_COPY(RibbonSystemMenu)
    QTN_DECLARE_EX_PRIVATE(RibbonSystemMenu)
};

class RibbonPageSystemRecentFileListPrivate;
class QTITAN_EXPORT RibbonPageSystemRecentFileList : public QWidget
{
    Q_OBJECT
public:
    RibbonPageSystemRecentFileList(const QString& caption);
    ~RibbonPageSystemRecentFileList() override;
public:
    QSize sizeHint() const override;
    void setSize(int size);
    int getSize() const; 
    QAction* getCurrentAction() const;
public Q_SLOTS:
    void updateRecentFileActions(const QStringList& files);
Q_SIGNALS:
    void openRecentFile(const QString& file);
protected:
    void paintEvent(QPaintEvent* event) override;
    void paintItems(QPainter* painter);
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
    void enterEvent(QEnterEvent* event) override;
#else
    void enterEvent(QEvent* event) override;
#endif
    void leaveEvent(QEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
private:
    friend class RibbonSystemMenu;
    Q_DISABLE_COPY(RibbonPageSystemRecentFileList)
    QTN_DECLARE_PRIVATE(RibbonPageSystemRecentFileList)
};

class RibbonPageSystemPopupPrivate;
class QTITAN_EXPORT RibbonPageSystemPopup : public PopupMenu
{
    Q_OBJECT
public:
    RibbonPageSystemPopup(const QString& caption, QWidget* parent = Q_NULL);
    ~RibbonPageSystemPopup() override;
public:
    QSize sizeHint() const override;
protected:
    bool event(QEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void paintMenuItem(QPainter* painter, QStyleOptionMenuItem* option) override;
private:
    Q_DISABLE_COPY(RibbonPageSystemPopup)
    QTN_DECLARE_EX_PRIVATE(RibbonPageSystemPopup)
};

QTITAN_END_NAMESPACE

#endif // QTN_RIBBONSYSTEMMENU_H
