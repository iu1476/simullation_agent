/****************************************************************************
**
** Qtitan Library by Developer Machines (DataGrid component for Qt.C++)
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

#ifndef QTN_GRID_DEF_H
#define QTN_GRID_DEF_H

#include <QSize>

#include "QtitanDef.h"

#define QTN_VERSION_DATAGRID_STR QTN_QUOTE(QTN_VERSION_DATAGRID)

QTITAN_BEGIN_NAMESPACE

extern const unsigned QtnGridDefHeaderWidthIndent;
extern const unsigned QtnGridDefHeaderHeightIndent;

extern const unsigned QtnGridDefColumnWidth;
extern const unsigned QtnGridDefColumnHeight;
extern const int QtnGridMinTableColumnWidth;
extern const int QtnGridMaxTableColumnWidth;
extern const int QtnGridColumnResizerIndent;
extern const unsigned QtnGridFieldChooserWidth;
extern const unsigned QtnGridFieldChooserHeight;
extern const int QtnGridAutoScrollIndent;
extern const int QtnGridAutoScrollWaitInterval;
extern const int QtnQuickCustomizeButtonSize;
extern const int QtnGridSummaryCellBorder;
extern const int QtnGridSummaryCellWidth;
extern const int QtnGridColumnIndexInvalid;
extern const int QtnGridGroupRowIndent;
extern const int QtnGridNormalScrollStep;
extern const int QtnGridWebScrollStep;
extern const int QtnGridOffice11GroupRowHeightIncrement;
extern const int QtnGridOffice11GroupRowLine;
extern const int QtnGridColumnFilterItemsMaximumCount;
extern const int QtnGridFastScrollEffectDuration;
extern const int QtnGridFilterPanelPeer;
extern const int QtnGridNewRowIndent;
extern const int QtnGridTextEditorPadding;
extern const int QtnGridPreviewExpandButtonHeight;
extern const int QtnGridDoubleLinesIndent;
extern const int QtnGridPreviewWidgetIndent;
extern const int QtnGridFindEditBoxMinWidth;
extern const double QtnGridMinZoomFactor;
extern const double QtnGridMaxZoomFactor;

extern const char* QtnGridColumnsString;
extern const char* QtnGridBandsString;
extern const char* QtnGridFieldsString;
extern const char* QtnGridFieldChooserString;
extern const char* QtnGridColumnsQuickCustomizationToolTip;
extern const char* QtnGridBandsQuickCustomizationToolTip;
extern const char* QtnGridFilterButtonToolTip;
extern const char* QtnGridRemoveColumnString;
extern const char* QtnGridGroupFootersString;
extern const char* QtnGridRemoveRowString;
extern const char* QtnGridEmptyFieldChooserColumnString;
extern const char* QtnGridEmptyFieldChooserBandString;
extern const char* QtnAddNewRowString;
extern const char* QtnGridHeaderString;
extern const char* QtnGridIsNotConfiguredString;
extern const char* QtnGridValidationErrorString;
extern const char* QtnGridDataErrorString;
extern const char* QtnGridDataErrorDescription_001_String;
extern const char* QtnGridDataErrorDescription_002_String;
extern const char* QtnGridDataErrorDescription_003_String;
extern const char* QtnGridDataErrorDescription_004_String;
extern const char* QtnGridDataErrorDescription_005_String;
extern const char* QtGridDelegateErrorString;
extern const char* QtnGridEmptyFilterString;
extern const char* QtnGridSetFilterTitleString;
extern const char* QtnGridFilterBlanksString;
extern const char* QtnGridFilterNoBlanksString;
extern const char* QtnGridFilterSelectAllString;
extern const char* QtnGridFilterUnselectAllString;
extern const char* QtnGridFilterCustomString;

extern const char* QtnGridFilterDialogString;
extern const char* QtnGridFilterEditorDialogString;

extern const char* QtnGridFilterHistoyString;
extern const char* QtnGridFilterStatusText;
extern const char* QtnGridFilterHistoryText;
extern const char* QtnGridColumnMenuString;
extern const char* QtnGridPreviewRowString;
extern const char* QtnGridFixedLeftString;
extern const char* QtnGridFixedRightString;
extern const char* QtnGridFixedTopString;
extern const char* QtnGridFixedBottomString;

extern const char* QtnGridTrueString;
extern const char* QtnGridFalseString;
extern const char* QtnGridOkString;
extern const char* QtnGridCancelString;
extern const char* QtnGridCloseString;
extern const char* QtnGridResetString;
extern const char* QtnGridBackString;
extern const char* QtnGridForwardString;
extern const char* QtnGridFilterString;
extern const char* QtnGridSettingsString;
extern const char* QtnGridCaseSensitiveString;

extern const char* QtnGridCaseSensitiveToolTip;
extern const char* QtnGridFilterToolTip;

extern const char* QtnGridFindPlaceholderTextString;

extern const char* QtnGridActionLoadString;
extern const char* QtnGridActionSaveString;
extern const char* QtnGridActionCopyString;
extern const char* QtnGridActionPasteString;
extern const char* QtnGridActionZoomInString;
extern const char* QtnGridActionZoomOutString;
extern const char* QtnGridActionAdjustSizeString;
extern const char* QtnGridActionActualSizeString;
extern const char* QtnGridActionPrintString;
extern const char* QtnGridActionFilterString;
extern const char* QtnGridActionFilterEditorString;
extern const char* QtnGridActionFindString;
extern const char* QtnGridActionBestFitString;
extern const char* QtnGridActionFooterString;

extern const char* QtnGridActionSortAscendingString;
extern const char* QtnGridActionSortDescendingString;
extern const char* QtnGridActionClearSortingString;

extern const char* QtnGridActionExpandAllString;
extern const char* QtnGridActionCollapseAllString;
extern const char* QtnGridActionGroupByThisColumnString;
extern const char* QtnGridActionGroupByBoxString;

extern const char* QtnGridActionAlignmentString;
extern const char* QtnGridActionLeftString;
extern const char* QtnGridActionRightString;
extern const char* QtnGridActionCenterString;
extern const char* QtnGridActionSumString;
extern const char* QtnGridActionMinString;
extern const char* QtnGridActionMaxString;
extern const char* QtnGridActionCountString;
extern const char* QtnGridActionAverageString;
extern const char* QtnGridActionNoneString;

extern const char* QtnGridSumTextString;
extern const char* QtnGridMinTextString;
extern const char* QtnGridMaxTextString;
extern const char* QtnGridAverageTextString;
extern const char* QtnGridCellString;
extern const char* QtnGridCellsString;
extern const char* QtnGridOpenFileString;
extern const char* QtnGridSaveAsString;

extern const char* QtnGridFilterEqualString;
extern const char* QtnGridFilterNotEqualString;
extern const char* QtnGridFilterLessString;
extern const char* QtnGridFilterLessOrEqualString;
extern const char* QtnGridFilterGreaterString;
extern const char* QtnGridFilterGreaterOrEqualString;
extern const char* QtnGridFilterLikekString;
extern const char* QtnGridFilterNotLikekString;
extern const char* QtnGridFilteIsBlankString;
extern const char* QtnGridFilterIsNotBlankString;

extern const char* QtnGridFilterColumnString;
extern const char* QtnGridFilterFindWhatString;
extern const char* QtnGridFilterSearchInResultsString;

extern const char* QtnGridFilterORString;
extern const char* QtnGridFilterANDString;
extern const char* QtnGridFilterANDNOTString;
extern const char* QtnGridFilterNOTString;
extern const char* QtnGridFilterEditorAddGroupString;
extern const char* QtnGridFilterEditorAddConditionString;
extern const char* QtnGridFilterEditorRemoveConditionString;
extern const char* QtnGridFilterEditorClearAllString;
extern const char* QtnGridFilterEditorButtonString;
extern const char* QtnGridFilterEditorButtonToolTip;
extern const char* QtnGridFilterAutoHidePanelToolTip;
extern const char* QtnGridFilterActiveToolTip;
extern const char* QtnGridFilterHistoryButtonToolTip;

extern const char* QtnGridCardItemTitleRecordString;
extern const QSize QtnRowsQuickFrozenButtonSize;
extern const QSize QtnGridCloseButtonSize;
extern const QSize QtnGridNewRowIconSize;
extern const int QtnGridFieldChooserPanelIndent;

extern QTITAN_EXPORT const char* getGridVersion();

QTITAN_END_NAMESPACE

#endif //QTN_GRID_DEF_H

