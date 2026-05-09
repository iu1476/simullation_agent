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
#ifndef QTN_WINDOWTITLEBAR_WIN_H
#define QTN_WINDOWTITLEBAR_WIN_H


#include "QtnWindowTitleBarPrivate.h"
#include "QtnPlatform_win.h"

#ifdef QTN_PRIVATE_HEADERS
#include <qpa/qplatformwindow.h>
#include <qpa/qplatformnativeinterface.h>
#endif
#include <QAbstractNativeEventFilter>

QTITAN_BEGIN_NAMESPACE

class WindowTitleBarGlowManager;
class WindowsStyleMouseHandlerWin;

/* WindowTitleBarPrivateWin */
class WindowTitleBarPrivateWin : public WindowTitleBarPrivate,
                                 public QAbstractNativeEventFilter
{
public:
    WindowTitleBarPrivateWin();
    virtual ~WindowTitleBarPrivateWin();
public:
    HWND winId() const;
    virtual void update(const QRect& rect);
    virtual void update(const QRegion& region);
    virtual bool isActive() const;
    virtual void showSystemMenu(const QPoint& pos);
public:
    bool isAeroGlassEnabled() const;
    void setAeroGlassEnabled(bool enabled);
    void setTransitionsEffectEnabled(bool enabled);

    virtual void nativeCommand(QMouseEvent* event, Qt::WindowFrameSection frameSection);
    void execNativeCommand(const QPoint& pos);
protected:
    bool isCompositionEnabled() const;
    bool isCompositionSupported() const;
#ifdef QTN_QT6
    bool nativeEventFilter(const QByteArray& eventType, void* message, qintptr* result) override;
#else
    bool nativeEventFilter(const QByteArray& eventType, void* message, long* result) override;
#endif

    void initializeWindowUI();
    void finalizeWindowUI(bool destroyed);
    void forceNonClientSizeUpdate();
    bool updateDwmSettings(bool enabled);
    void updateWindowSize();
    virtual void styleChanged();
    virtual void updateSysButtonsRect();
    virtual QStyle::SubControl getHoverNativeSubControl(const QPoint& pos);

    bool handleMessage(MSG* msg, LRESULT& result);
    bool handleNonClientCreate();
    bool handleNonClientDestroy();
    bool handleNonClientPaint(HRGN updateRegion);
    bool handleNonClientCalcSize(NCCALCSIZE_PARAMS* sizeParams, bool calcRects);
    bool handlePaint(); 
    bool handleNonClientMouseEvent(MSG* msg);
    int handleNonClientHitTest(LPPOINT ptHit);

    void setRedraw(bool redraw);
    bool isIconic() const;
    void enforceMenuBackground();
    void paintNonClientAreaPart(HDC hdc, const QRegion& clipRegion, const QMargins& margins, Qt::WindowFrameSection section);
    void paintNonClientArea(HDC hdc);
protected:
    virtual bool installWindow() override;
    virtual void resetWindow() override;
    bool eventFilter(QObject* object, QEvent* event) override;
    void resizeNonClientEvent(const QSize& windowSize) override;
    QPoint mapFromGlobal(const QPoint& pos) const override;
    QPoint mapToGlobal(const QPoint& pos) const override;
    QPoint tranlateToNonClient(const QPoint& clientPos) override;
    bool isGlowEnabled() const override;
private:
    void setWindowsCustomMargins(const QMargins& margins);
    void checkMaximized();
    void fixupQtInternals(bool forceUpdate = true);
    void setTrackMouseEnabled(bool enabled);
    bool hasMaximizedStyle() const;
    bool hasMinimizedStyle() const;
    bool hasFullScreenStyle() const;
    bool hasSysMenuStyle() const;
    void setSysMenuStyle(bool enabled);
    QMargins extraFrameMargins() const;
    QMargins invisibleNonClientMaximizeMargins() const;
    QMargins calcSystemFrameMargins() const;
    QMargins calcWidndows10FrameMargins() const;
    bool nativeCommandNeeded() const;
private:
    bool m_isActive;
    bool m_isFinalized;
    bool m_aeroGlassEnabled;
    bool m_lockStyleChange;
    bool m_fixupQtNeeded;
    bool m_mouseTracking;
    bool m_fillClientArea;

    WindowTitleBarGlowManager* m_glowManager;
    LRESULT m_hitTest;
    int m_sysCommand;
    QRect m_normalizedRect;
};

QTITAN_END_NAMESPACE

#endif //QTN_WINDOWTITLEBAR_WIN_H

