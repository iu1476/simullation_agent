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
#ifndef QTN_NAVIGATIONMAINWINDOW_H
#define QTN_NAVIGATIONMAINWINDOW_H

#include <QMainWindow>
#include "QtnWindowTitleBar.h"
#include "QtnNavigationBar.h"

inline void initNavigationResource() { Q_INIT_RESOURCE(QtnNavigationBarResources); }

QTITAN_BEGIN_NAMESPACE

class NavigationStatusBar;

class QTITAN_EXPORT NavigationMainWindowQt : public QMainWindow
{
    Q_OBJECT
public:
    explicit NavigationMainWindowQt(QWidget* parent = Q_NULL, Qt::WindowFlags flags = Qt::WindowFlags());
    virtual ~NavigationMainWindowQt();
public:
    WindowTitleBar* titleBar() const;
    NavigationBar* navigationBar() const;
    void setNavigationBar(NavigationBar* navigationBar);
protected:
private:
    Q_DISABLE_COPY(NavigationMainWindowQt)
};

class QTITAN_EXPORT NavigationMainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit NavigationMainWindow(QWidget* parent = Q_NULL, Qt::WindowFlags flags = Qt::WindowFlags());
    virtual ~NavigationMainWindow();
public:
    WindowTitleBar* titleBar() const;
    NavigationBar* navigationBar() const;
    void setNavigationBar(NavigationBar* navigationBar);
    Qtitan::LayoutArea navigationBarArea() const;
    void setNavigationBarArea(Qtitan::LayoutArea area);
    QMenuBar* menuBar() const;
    void setMenuBar(QMenuBar *menubar);
    QWidget* menuWidget() const;
    void setMenuWidget(QWidget *menubar);
    QStatusBar *statusBar() const;
    void setStatusBar(QStatusBar *statusbar);
    QWidget* centralWidget() const;
    void setCentralWidget(QWidget* widget);
protected:
    virtual void paintEvent(QPaintEvent *event);
    virtual bool event(QEvent *event);
private:
    friend class NavigationMainWindowContainer;
    Q_DISABLE_COPY(NavigationMainWindow)
};

class QTITAN_EXPORT NavigationStatusBar : public QStatusBar
{
    Q_OBJECT
public:
    NavigationStatusBar(QWidget *parent = 0);
    virtual ~NavigationStatusBar();
protected:
private:
    Q_DISABLE_COPY(NavigationStatusBar)
};

QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATIONMAINWINDOW_H


