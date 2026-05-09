/****************************************************************************
**
** Qtitan Library by Developer Machines (Components for Qt.C++)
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
#ifndef QTN_WINDOWTITLEBARGLOWMANAGER_WIN_H
#define QTN_WINDOWTITLEBARGLOWMANAGER_WIN_H

#include <QSize>
#include <QColor>
#include <qt_windows.h>
#include "QtnWindowTitleBar_win.h"
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

#define GLOW_COUNT 4
class WindowTitleBarGlowWindow;
/* WindowTitleBarGlowManager  */
class WindowTitleBarGlowManager
{
public:
    WindowTitleBarGlowManager(WindowTitleBarPrivateWin* titleBar);
    ~WindowTitleBarGlowManager();
public:
    bool isVisible() const;
    void setVisible(bool visible);
    void setColor(const QColor& color);
    void updateWindowPos();
    HWND parentWinId() const;
    void setParentWinId(HWND winId);
    WindowTitleBarPrivateWin* titleBar() const;
protected:
    void showGlow(bool show);
    bool createGlowWindow(int index, Qt::WindowFrameSection section);
    bool createGlowWindows();
    void deleteGlowWindows();
    QSize systemBorders() const;
    QSize borderSize() const;
protected:
    HWND m_parentWinId;
    bool m_visible;
    byte m_transparency;
    WindowTitleBarPrivateWin* m_titleBar;
    WindowTitleBarGlowWindow* m_arrayWnd[GLOW_COUNT];
    QSize m_size;
    QColor m_color;
private:
    friend class WindowTitleBarGlowWindow;
};

QTITAN_END_NAMESPACE

#endif // QTN_WINDOWTITLEBARGLOWMANAGER_WIN_H
