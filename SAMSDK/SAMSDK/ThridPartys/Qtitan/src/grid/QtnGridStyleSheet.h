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

#ifndef QTN_GRIDSTYLESHEET_H
#define QTN_GRIDSTYLESHEET_H

#include <QVector>
#include <QVariant>
#include <QBrush>
#include <QColor>

#include "QtnGridDef.h"
#include "QtnGridControls.h"

QTITAN_BEGIN_NAMESPACE

#define QTN_QSS_PROPERTY(T, name, get, set) \
    Q_PROPERTY(T name READ get WRITE set) \
    T get () const; \
    void set (const T value);

#define QTN_STYLESHEET_PROPERTIES \
    QTN_QSS_PROPERTY(QColor, fixedSeparatorColor, getFixedSeparatorColor, setFixedSeparatorColor) \
    QTN_QSS_PROPERTY(int, fixedSeparatorWidth, getFixedSeparatorWidth, setFixedSeparatorWidth) \
    QTN_QSS_PROPERTY(int, fixedSeparatorStyle, getFixedSeparatorStyle, setFixedSeparatorStyle) \
    QTN_QSS_PROPERTY(QColor, viewBackgroundColor, getViewBackgroundColor, setViewBackgroundColor) \
    QTN_QSS_PROPERTY(int, headerHeight, getHeaderHeight, setHeaderHeight) \
    QTN_QSS_PROPERTY(QBrush, headerBrush, getHeaderBrush, setHeaderBrush) \
    QTN_QSS_PROPERTY(QColor, headerColor, getHeaderColor, setHeaderColor) \
    QTN_QSS_PROPERTY(QColor, headerTextColor, getHeaderTextColor, setHeaderTextColor) \
    QTN_QSS_PROPERTY(QFont, headerTextFont, getHeaderTextFont, setHeaderTextFont) \
    QTN_QSS_PROPERTY(int, headerTextFontSize, getHeaderTextFontSize, setHeaderTextFontSize) \
    QTN_QSS_PROPERTY(QString, headerTextFontFamily, getHeaderTextFontFamily, setHeaderTextFontFamily) \
    QTN_QSS_PROPERTY(QColor, headerBorderColor, getHeaderBorderColor, setHeaderBorderColor) \
    QTN_QSS_PROPERTY(int, headerBorderSize, getHeaderBorderSize, setHeaderBorderSize) \
    QTN_QSS_PROPERTY(int, headerBorderStyle, getHeaderBorderStyle, setHeaderBorderStyle) \
    QTN_QSS_PROPERTY(int, summaryItemHeight, getSummaryItemHeight, setSummaryItemHeight) \
    QTN_QSS_PROPERTY(QColor, summaryItemTextColor, getSummaryItemTextColor, setSummaryItemTextColor) \
    QTN_QSS_PROPERTY(QColor, summaryItemBackgroundColor, getSummaryItemBackgroundColor, setSummaryItemBackgroundColor) \
    QTN_QSS_PROPERTY(QColor, summaryItemBorderColor, getSummaryItemBorderColor, setSummaryItemBorderColor) \
    QTN_QSS_PROPERTY(int, summaryItemBorderSize, getSummaryItemBorderSize, setSummaryItemBorderSize) \
    QTN_QSS_PROPERTY(int, summaryItemBorderStyle, getSummaryItemBorderStyle, setSummaryItemBorderStyle) \
    QTN_QSS_PROPERTY(int, summaryGroupItemHeight, getSummaryGroupItemHeight, setSummaryGroupItemHeight) \
    QTN_QSS_PROPERTY(QColor, summaryGroupItemTextColor, getSummaryGroupItemTextColor, setSummaryGroupItemTextColor) \
    QTN_QSS_PROPERTY(QColor, summaryGroupItemBackgroundColor, getSummaryGroupItemBackgroundColor, setSummaryGroupItemBackgroundColor) \
    QTN_QSS_PROPERTY(QColor, summaryGroupItemBorderColor, getSummaryGroupItemBorderColor, setSummaryGroupItemBorderColor) \
    QTN_QSS_PROPERTY(int, summaryGroupItemBorderSize, getSummaryGroupItemBorderSize, setSummaryGroupItemBorderSize) \
    QTN_QSS_PROPERTY(int, summaryGroupItemBorderStyle, getSummaryGroupItemBorderStyle, setSummaryGroupItemBorderStyle) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel0, getGroupColorLevel0, setGroupColorLevel0) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel1, getGroupColorLevel1, setGroupColorLevel1) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel2, getGroupColorLevel2, setGroupColorLevel2) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel3, getGroupColorLevel3, setGroupColorLevel3) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel4, getGroupColorLevel4, setGroupColorLevel4) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel5, getGroupColorLevel5, setGroupColorLevel5) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel6, getGroupColorLevel6, setGroupColorLevel6) \
    QTN_QSS_PROPERTY(QColor, groupColorLevel7, getGroupColorLevel7, setGroupColorLevel7) \
    QTN_QSS_PROPERTY(int, keepGroupLevelExpanded, getKeepGroupLevelExpanded, setKeepGroupLevelExpanded) \
    QTN_QSS_PROPERTY(bool, columnAutoWidth, getColumnAutoWidth, setColumnAutoWidth) \
    QTN_QSS_PROPERTY(bool, rowAutoHeight, getRowAutoHeight, setRowAutoHeight) \
    QTN_QSS_PROPERTY(QPixmap, focusRowIndicatorIcon, getFocusRowIndicatorIcon, setFocusRowIndicatorIcon) \
    QTN_QSS_PROPERTY(QPixmap, sortAscendingIcon, getSortAscendingIcon, setSortAscendingIcon) \
    QTN_QSS_PROPERTY(QPixmap, sortDescendingIcon, getSortDescendingIcon, setSortDescendingIcon) \
    QTN_QSS_PROPERTY(QPixmap, columnFilterToolIcon, getFilterToolIcon, setFilterToolIcon) \
    QTN_QSS_PROPERTY(QPixmap, columnFilterToolBoldIcon, getFilterToolBoldIcon, setFilterToolBoldIcon) \
    QTN_QSS_PROPERTY(QPixmap, columnMenuToolIcon, getColumnMenuToolIcon, setColumnMenuToolIcon) \
    QTN_QSS_PROPERTY(QPixmap, checkBoxOnIcon, getCheckBoxOnIcon, setCheckBoxOnIcon) \
    QTN_QSS_PROPERTY(QPixmap, checkBoxOffIcon, getCheckBoxOffIcon, setCheckBoxOffIcon) \
    QTN_QSS_PROPERTY(QPixmap, filterCheckBoxOnIcon, getFilterCheckBoxOnIcon, setFilterCheckBoxOnIcon) \
    QTN_QSS_PROPERTY(QPixmap, filterCheckBoxOffIcon, getFilterCheckBoxOffIcon, setFilterCheckBoxOffIcon) \
    QTN_QSS_PROPERTY(QPixmap, editorPopupOkIcon, getEditorPopupOkIcon, setEditorPopupOkIcon) \
    QTN_QSS_PROPERTY(QPixmap, editorPopupCancelIcon, getEditorPopupCancelIcon, setEditorPopupCancelIcon) \
    QTN_QSS_PROPERTY(QPixmap, editorPopupCrossIcon, getEditorPopupCrossIcon, setEditorPopupCrossIcon) \
    QTN_QSS_PROPERTY(int, gridLineWidth, getGridLineWidth, setGridLineWidth) \
    QTN_QSS_PROPERTY(int, columnHeight, getColumnHeight, setColumnHeight) \
    QTN_QSS_PROPERTY(int, cellHeight, getCellHeight, setCellHeight) \
protected: \
    GridStyleSheetInfo m_styleSheetInfo;
class GridBase;
class GridStyleSheetInfo
{
public:
    enum PropID
    {
        invalidPropertyId = -1,
        fixedSeparatorColorId = 0,
        fixedSeparatorWidthId,
        fixedSeparatorStyleId,
        viewBackgroundColorId,
        headerHeightId,
        headerColorId,
        headerBrushId,
        headerTextColorId,
        headerTextFontId,
        headerTextFontSizeId,
        headerTextFontFamilyId,
        headerBorderColorId,
        headerBorderSizeId,
        headerBorderStyleId,
        summaryItemHeightId,
        summaryItemTextColorId,
        summaryItemBackgroundColorId,
        summaryItemBorderColorId,
        summaryItemBorderSizeId,
        summaryItemBorderStyleId,
        summaryGroupItemHeightId,
        summaryGroupItemTextColorId,
        summaryGroupItemBackgroundColorId,
        summaryGroupItemBorderColorId,
        summaryGroupItemBorderSizeId,
        summaryGroupItemBorderStyleId,
        groupColorLevel0Id,
        groupColorLevel1Id,
        groupColorLevel2Id,
        groupColorLevel3Id,
        groupColorLevel4Id,
        groupColorLevel5Id,
        groupColorLevel6Id,
        groupColorLevel7Id,
        keepGroupLevelExpandedId,
        columnAutoWidthId,
        rowAutoHeightId,
        focusRowIndicatorIconId,
        sortAscendingIconId,
        sortDescendingIconId,
        columnFilterToolIconId,
        columnFilterToolBoldIconId,
        columnMenuToolIconId,
        checkBoxOnIconId,
        checkBoxOffIconId,
        filterCheckBoxOnIconId,
        filterCheckBoxOffIconId,
        editorPopupOkIconId,
        editorPopupCancelIconId,
        editorPopupCrossIconId,
        gridLineWidthId,
        columnHeightId,
        cellHeightId,
        lastId
    };

    GridStyleSheetInfo();
    virtual ~GridStyleSheetInfo();
    void clear();
    const QVariant& getProperty(GridStyleSheetInfo::PropID id) const;
    void setProperty(GridStyleSheetInfo::PropID id, const QVariant& value);
    static const QVariant& getProperty(GridBase* grid, GridStyleSheetInfo::PropID id);
    static QWidget* getCheckBox(GridBase* grid);
    static QWidget* getRowCheckBox(GridBase* grid);
    static QWidget* getRowRadioButton(GridBase* grid);
    static QWidget* getFieldChooserButton(GridBase* grid);
    static QWidget* getListView(GridBase* grid);
private:
    QVector<QVariant> m_values;
    GridCheckBox* checkBox;
    GridRowCheckBox* rowCheckBox;
    GridRowRadioButton* rowRadioButton;
};

extern int QtPenStyle_to_QtCssValue(Qt::PenStyle style);
extern Qt::PenStyle QtCssValue_to_QtPenStyle(int style);

QTITAN_END_NAMESPACE

#endif //QTN_GRIDSTYLESHEET_H
