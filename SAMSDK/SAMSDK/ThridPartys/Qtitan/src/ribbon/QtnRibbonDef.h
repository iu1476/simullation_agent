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

#ifndef QTN_RIBBON_DEF_H
#define QTN_RIBBON_DEF_H

#include <QSize>
#include "QtitanDef.h"

QTITAN_BEGIN_NAMESPACE

class RibbonPage;
class RibbonGroup;
typedef QList<RibbonPage*> RibbonPageList;
typedef QList<RibbonGroup*> RibbonGroupList;

#define QTN_VERSION_RIBBON_STR QTN_QUOTE(QTN_VERSION_RIBBON)

extern QTITAN_EXPORT const char* QtnRibbonCustomizeQuickAccessToolBarDotString;
extern QTITAN_EXPORT const char* QtnRibbonCustomizeQuickAccessToolBarString;
extern QTITAN_EXPORT const char* QtnRibbonShowQuickAccessToolBarBelowString;
extern QTITAN_EXPORT const char* QtnRibbonShowQuickAccessToolBarAboveString;
extern QTITAN_EXPORT const char* QtnRibbonCustomizeActionString;
extern QTITAN_EXPORT const char* QtnRibbonMinimizeActionString;

extern const char* QtnRibbonCustomizeDialogOptionsString;
extern const char* QtnRibbonSimplifiedRibbonActionString;
extern const char* QtnRibbonSimplifiedRibbonActionToolTipsString;
extern const char* QtnRibbonRecentDocumentsString;
extern const char* QtnRibbonUntitledString;
extern const char* QtnRibbonSeparatorString;
extern const char* QtnRibbonNewPageString;
extern const char* QtnRibbonNewGroupString;
extern const char* QtnRibbonAddCommandWarningString;
extern const char* QtnRibbonSearchBarSearchString;
extern const char* QtnRibbonSearchBarGetHelpString;
extern const char* QtnRibbonSearchBarHelpString;
extern const char* QtnRibbonSearchBarActionsString;
extern const char* QtnRibbonSearchBarSuggestedActionsString;
extern const QSize QtnRibbonGalleryItemSize;
extern const char* QtnRibbonGalleryItemString;

extern QTITAN_EXPORT const char* getRibbonVersion();

QTITAN_END_NAMESPACE

#endif //QTN_RIBBON_DEF_H

