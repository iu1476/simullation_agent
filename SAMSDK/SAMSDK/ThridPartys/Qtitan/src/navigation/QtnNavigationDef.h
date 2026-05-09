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
#ifndef QTN_NAVIGATIONDEF_H
#define QTN_NAVIGATIONDEF_H

#include <QWidget>

#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

#define QTN_VERSION_NAVIGATION_STR QTN_QUOTE(QTN_VERSION_NAVIGATION)
extern QTITAN_EXPORT const char* getNavigationUIVersion();

extern const int QtnNavigationSplitButtonSize;
extern const int QtnNavigationSplitButtonSeparatorThickness;
extern const int QtnNavigationButtonIndent;
extern const int QtnNavigationButtonMinSize;
extern const int QtnNavigationSystemSplitterThickness;
extern const int QtnNavigationBarHeight;
extern const int QtnNavigationMenuPageIndent;
extern const int QtnNavigationMenuItemIndent;
extern const int QtnNavigationTileMenuItemWidth;
extern const int QtnNavigationTileMenuItemHeight;
extern const int QtnNavigationBackstageMenuItemIconSize;
extern const int QtnNavigationBackstageMenuItemIndent;
extern const int QtnNavigationBackstageMenuGroupTitleIndent;
extern const int QtnNavigationHelpPanelContentIndent;
extern const int QtnMainMenuItemMenuEffectIndent;
extern const QSize QtnNavigationViewButtonSize;

extern QRect qtn_align_menu_rect(Qtitan::LayoutArea area, const QRect& rect, const QSize& size);
extern int qtn_get_orientration_length(Qt::Orientation orientation, const QSize& s);
extern Qtitan::LayoutArea qtn_get_bar_window_area(QWidget* widget);
extern QRect qtn_calc_central_rect(QWidget* widget);
extern void qtn_paint_item_background(QPainter* painter, const QRect& rect, bool underMouse, bool down);

QTITAN_END_NAMESPACE

#endif //QTN_NAVIGATIONDEF_H

