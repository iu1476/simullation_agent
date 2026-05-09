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

#ifndef QTN_GRIDBASE_H
#define QTN_GRIDBASE_H

#include <QStyleOption>
#include <QMenu>
#include <QTextDocument>

#include <QAbstractItemView>
#include <QHash>

#include "QtnAbstractScrollArea.h"
#include "QtnGridDef.h"
#include "QtnGridModelController.h"
#include "QtnGridFilter.h"
#include "QtnGridEditors.h"
#include "QtnGridStyleSheet.h"

#ifndef QTITAN_NO_PRINTSUPPORT
#include <QPrinter>
#endif

inline void initGridResource()
{
    Q_INIT_RESOURCE(QtnGridResources);
    Q_INIT_RESOURCE(QtnGridTranslations);
}

QTITAN_BEGIN_NAMESPACE

class GridBase;
class GridViewBase;
class GridColumnBase;
class GridViewPrimitiveBase;
class GridFieldChooserProvider;
class GridViewOptions;
class EditorEventArgs;
class EditorValidationEventArgs;
class ColumnGroupArgs;
class GridEditor;
class GridEditorRepository;
class GridEditorStyleOption;
class FilterDialog;
class GridColumnFilterPopup;
class GridTableCellPrimitive;
class CellMouseClickHandler;
class GridTableColumn;
class GridColumn;
class EditorLinkEventArgs;
class GridColumnEditor;
class GridSummaryCellPrimitive;
class GridViewSelectionHandler;
class GridCellButtonInfo;
class GridViewOptionsAbstract;
class GridNativeDragObject;
class GraphicPrimitive;
class GridViewport;

class QTITAN_EXPORT GridHitInfo
{
public:
    enum Info {
        Unknown = 0,
        GroupPanel,
        FieldChooser,
        View,
        Column,
        TabColumn,
        ColumnFilterButton,
        Band,
        Cell,
        PreviewCell,
        Row,
        Rows,
        CellButton,
        GroupSummaryCell,
        FooterSummaryCell,
        GroupRow,
        GroupBranchButton,
    };
    GridHitInfo(Info info, GridViewBase* view, const QRect& rect, int rowIndex, int columnIndex);
    Info info() const;
    GridViewBase* view() const;
    const QRect& rect() const;
    GridRow row() const;
    int columnIndex() const;
    QModelIndex modelIndex() const;
private:
    Info m_info;
    GridViewBase* m_view;
    QRect m_rect;
    GridCell m_cell;
    friend class GridBase;
};

class QTITAN_EXPORT GridThemeManager
{
public:
    enum IconKind
    {
        NoIcon = 0,
        QuickButtonIcon,
        FocusRowIndicatorIcon,
        ColumnFilterToolIcon,
        ColumnFilterToolBoldIcon,
        ColumnMenuToolIcon,
        SortAscendingIcon,
        SortDescendingIcon,
        FrozenPinOnIcon,
        FrozenPinOffIcon,
        FrozenPlaceTopIcon,
        FrozenPlaceBottomIcon,
        DragDropBoxIcon,
        FocusRowEditIcon,
        FocusRowEditModifyIcon,
        FocusRowEditValidIcon,
        ZoomInIcon,
        ZoomOutIcon,
        NewRowIcon,
        TextButtonIcon,
        ClearButtonIcon,
        ChoiceButtonIcon,
        SettingsButtonIcon,
        SelectButtonIcon,
        FieldChooserIcon,
        GroupByBoxIcon,
        GroupByColumnIcon,
        AlignLeftIcon,
        AlignCenterIcon,
        AlignRightIcon,
        FixedLeftIcon,
        FixedRightIcon,
        CheckBoxOnIcon,
        CheckBoxOffIcon,
        FilterCheckBoxOnIcon,
        FilterCheckBoxOffIcon,
        PreviewRowButtonExpand,
        PreviewRowButtonCollapse,
        FilterAddConditionButton,
        FilterEditorIcon,
        FilterClearAllIcon,
        EditorPopupOk,
        EditorPopupCancel,
        EditorPopupCross
    };
    void setShadeColor(const QColor& color);
    const QColor& shadeColor() const;
    const QPalette& shadePalette() const;
    void setShadePalette(const QPalette& palette);
    const QPen& shadePen() const;
    const QPixmap& getIcon(IconKind kind, const QSize& size) const;
    void setIcon(IconKind kind, const QPixmap& pixmap);
    QPalette createGroupPalette(int depth);
    const QBrush& shadeBackgroundBrush() const;
    void setShadeBackgroundBrush(const QBrush& background);
    void setShadeBackground(const QPixmap& background);
    QGradient shadeGradient(const QRect& rect);
    void updateViews();
protected:
    GridThemeManager();
    void addGrid(GridBase* grid);
    void removeGrid(GridBase* grid);
    bool hasGrid() const;
    void styleChanged();
    void updatePalette(const QPalette& palette, const QColor& color);
private:
    QList<GridBase *> m_grids;
    QPalette m_shadePalette;
    QColor m_shadeColor;
    QPen m_shadePen;
    QBrush m_shadeBackground;
    typedef QHash<QSize, QPixmap> IconSizeMap;
    typedef QHash<IconKind, IconSizeMap> IconCache;
    typedef QHash<IconKind, QPixmap> CustomIconMap;
    IconCache m_iconCache;
    CustomIconMap m_customIconMap;
    friend class GridBase;
    friend class GridViewport;
};

class QTITAN_EXPORT GridBase: public AbstractScrollArea
{
    Q_OBJECT
    Q_PROPERTY(GridViewBase* rootView READ rootView)
    QTN_STYLESHEET_PROPERTIES
public:

    enum SaveOptionFlag
    {
        SaveNone = 0x000,
        SaveAutoFormatting = 0x001,
        SaveLayout = 0x002,
        SaveFilter = 0x004,
        SaveFilterHistory = 0x008,
        SaveFindPanel = 0x010,
        SaveSummary = 0x020,
        SaveRows = 0x040,
        SaveAll = SaveAutoFormatting | SaveLayout | SaveFilter | SaveFilterHistory | SaveFindPanel | SaveSummary | SaveRows
    };
    Q_DECLARE_FLAGS(SaveOption, SaveOptionFlag)

    GridBase(QWidget* parent = Q_NULL);
    ~GridBase() override;
    template<typename View> View* view() const { return qobject_cast<View*>(rootView()); }
    GridViewBase* rootView() const;
#ifndef QTN_NOUSE_XML_MODULE
    bool saveLayoutToXML(IXmlStreamWriter* xmlwriter, SaveOption option = SaveAll);
    bool loadLayoutFromXML(IXmlStreamReader* xmlreader);
#endif
    bool saveLayoutToFile(const QString& fileName, SaveOption option = SaveAll);
    bool loadLayoutFromFile(const QString& fileName);
    bool saveLayoutToDevice(QIODevice* device, SaveOption option = SaveAll);
    bool loadLayoutFromDevice(QIODevice* device);
    QSize sizeHint() const override;
    GridHitInfo hitInfo(const QPoint& pos);
    QList<GridHitInfo> hitInfoAll() const;
    static GridThemeManager* themeManager();
    static bool loadTranslation(const QString& country = QString()); //Format de_DE, fr_FR, ru_RU
    static QString tr_compatible(const char *s, const char *c = Q_NULL);
protected:
    double scaleFactor() const override;
    bool setScaleFactor(double factor) override;
    void scrollContentsBy(int dx, int dy) override;
    bool event(QEvent*) override;
    bool viewportEvent(QEvent* e) override;
    void setRootView(GridViewBase* view);
    virtual void paletteChanged();
    virtual void fontChanged();
    virtual void styleChanged();
protected:
    GridViewport* m_viewport;
    int m_viewType;
};

class QTITAN_EXPORT GridCellButtonStyleOption : public QStyleOption
{
public:
    GridCellButtonStyleOption(int version = QStyleOption::Version, int type = QStyleOption::SO_Default);
};

class QTITAN_EXPORT DragDropArgs: public BaseEventArgs
{
public:
    explicit DragDropArgs(QMimeData* mimeData, int row, int column, const QModelIndex& parentIndex);
    QMimeData* mimeData() const;
    void setMimeData(QMimeData* data);
    Qt::DropActions supportedDropActions() const;
    void setSupportedDropActions(Qt::DropActions actions);
    Qt::DropAction defaultDropAction() const;
    void setDefaultDropAction(Qt::DropAction action);
    int row() const;
    int column() const;
    const QModelIndex& parentIndex() const;
    bool isAccepted() const;
    void setAccepted(bool accepted);
private:
    QMimeData* m_mimeData;
    Qt::DropActions m_supportedDropActions;
    Qt::DropAction m_defaultDropAction;
    int m_row;
    int m_column;
    QModelIndex m_parentIndex;
    bool m_accepted;
};

class QTITAN_EXPORT DragArgs: public DragDropArgs
{
public:
    explicit DragArgs(QMimeData* mimeData);
    const QModelIndexList& indexes() const;
    void setIndexes(const QModelIndexList& indexes);
    const QPixmap& pixmap() const;
    void setPixmap(const QPixmap& pixmap);
private:
    QModelIndexList m_indexes;
    QPixmap m_pixmap;
};

class QTITAN_EXPORT NewRowEventArgs: public BaseEventArgs
{
public:
    explicit NewRowEventArgs();
    bool isModified() const;
    void setModified(bool modified);
private:
    bool m_modified;
};

class QTITAN_EXPORT ColumnGroupArgs: public BaseEventArgs
{
public:
    explicit ColumnGroupArgs(GridColumnBase* column, int groupIndex);
    GridColumnBase* column() const;
    int groupIndex() const;
private:
    GridColumnBase* m_column;
    int m_groupIndex;
};

class QTITAN_EXPORT ErrorEventArgs: public BaseEventArgs
{
public:
    explicit ErrorEventArgs(GridViewBase* view, const QString& error, const QString& description);
    ~ErrorEventArgs() override;
    GridViewBase* view() const;
    const QString& error() const;
    const QString& description() const;
    void setDescription(const QString& description);
private:
    GridViewBase* m_view;
    QString m_error;
    QString m_description;
};

class QTITAN_EXPORT ContextMenuEventArgs: public BaseEventArgs
{
public:
    explicit ContextMenuEventArgs(GridViewBase* view, QMenu* contextMenu, const GridHitInfo& info);
    ~ContextMenuEventArgs() override;
    GridViewBase* view() const;
    QMenu* contextMenu() const;
    const GridHitInfo& hitInfo() const;
private:
    GridViewBase* m_view;
    QMenu* m_contextMenu;
    GridHitInfo m_hitInfo;
};

class QTITAN_EXPORT ColumnFilterMenuArgs : public BaseEventArgs
{
public:
    explicit ColumnFilterMenuArgs(GridViewBase* view, 
        GridColumn* column, QAbstractItemModel* model);
    GridViewBase* view() const;
    GridColumn* column() const;
    QAbstractItemModel* model() const;
private:
    GridViewBase* m_view;
    GridColumn* m_column;
    QAbstractItemModel* m_model;
};

class QTITAN_EXPORT RowRemovingEventArgs : public BaseEventArgs
{
public:
    explicit RowRemovingEventArgs(GridViewBase* view, const QList<int>& modelRows);
    QModelIndex index(int i) const;
    int count() const;
private:
    GridViewBase* m_view;
    const QList<int>& m_modelRows;
};

class QTITAN_EXPORT ColumnClickEventArgs : public BaseEventArgs
{
public:
    explicit ColumnClickEventArgs(GridColumnBase* column);
    GridColumnBase* column() const;
private:
    GridColumnBase* m_column;
};

class QTITAN_EXPORT ColumnLinkEventArgs : public ColumnClickEventArgs
{
public:
    explicit ColumnLinkEventArgs(GridColumnBase* column, const QString& anchor);
    const QString& anchor() const;
private:
    QString m_anchor;
};

class QTITAN_EXPORT RowClickEventArgs : public BaseEventArgs
{
public:
    explicit RowClickEventArgs(const GridRow& gridRow);
    const GridRow& row() const;
private:
    GridRow m_row;
};

class QTITAN_EXPORT PreviewRowLinkEventArgs : public RowClickEventArgs
{
public:
    explicit PreviewRowLinkEventArgs(const GridRow& gridRow, const QString& anchor);
    const QString& anchor() const;
private:
    QString m_anchor;
};


class QTITAN_EXPORT CellClickEventArgs : public BaseEventArgs
{
public:
    explicit CellClickEventArgs(const GridCell& cell);
    ~CellClickEventArgs() override;
    const GridCell& cell() const;
private:
    GridCell m_cell;
};

class QTITAN_EXPORT SummaryTextEventArgs : public BaseEventArgs
{
public:
    explicit SummaryTextEventArgs(GridModelDataBinding* binding, 
        GridSummary::SummaryType type, const QVariant& value, const QString& text);
    GridModelDataBinding* dataBinding() const;
    const QString& text() const;
    void setText(const QString& t);
    const QColor& textColor() const;
    void setTextColor(const QColor& color);
    const QColor& backgroundColor() const;
    void setBackgroundColor(const QColor& color);
    Qt::Alignment textAlignment() const;
    void setTextAlignment(Qt::Alignment alignment);
    GridSummary::SummaryType type() const;
    const QVariant& value() const;
private:
    GridModelDataBinding* m_binding;
    QString m_text;
    GridSummary::SummaryType m_type;
    QVariant m_value;
    QColor m_color;
    QColor m_backgroundColor;
    Qt::Alignment m_textAlignment;
};

class QTITAN_EXPORT SummaryGroupTextEventArgs : public SummaryTextEventArgs
{
public:
    explicit SummaryGroupTextEventArgs(GridModelDataBinding* binding, 
        GridSummary::SummaryType type, const QVariant& value, int modelGroupColumn, const QString& text);
    int modelGroupColumn() const;
private:
    int m_modelGroupColumn;
};

class QTITAN_EXPORT PreviewRowArgs : public BaseEventArgs
{
public:
    explicit PreviewRowArgs(const GridRow& gridRow, QWidget* widget);
    const GridRow& row() const;
    QModelIndex index() const;
    QWidget* widget() const;
    void setWidget(QWidget* widget);
private:
    GridRow m_row;
    QWidget* m_widget;
};

class QTITAN_EXPORT EditorEventArgs : public BaseEventArgs
{
public:
    explicit EditorEventArgs(const GridColumnBase* column, const GridRow& row, GridEditor::ActivationPolicyFlag activationPolicy);
    const GridColumnBase* column() const;
    const GridRow& row() const;
    GridModelDataBinding* dataBinding() const;
    GridEditor::ActivationPolicyFlag activationPolicy() const;
private:
    const GridColumnBase* m_column;
    GridRow m_row;
    GridEditor::ActivationPolicyFlag m_activationPolicy;
};

class QTITAN_EXPORT EditorLinkEventArgs : public EditorEventArgs
{
public:
    explicit EditorLinkEventArgs(const GridColumnBase* column, const GridRow& row, const QString& anchor);
    const QString& anchor() const;
private:
    QString m_anchor;
};

class QTITAN_EXPORT EditorValidationEventArgs : public BaseEventArgs
{
public:
    friend class GridEditorBase;
    explicit EditorValidationEventArgs(GridEditor* editor, const QVariant& editingValue, const QVariant& editValue);
    const QVariant& editingValue() const;
    void setEditingValue(const QVariant& value);
    const QVariant& editValue() const;
    bool isValueValid() const;
    void setValueValid(bool valid);
    void setErrorHint(const QString& hint);
    const QString& errorHint() const;
    GridModelDataBinding* dataBinding() const;
    QModelIndex modelIndex() const;
private:
    bool m_valueValid;
    QString m_hint;
    QVariant m_editingValue;
    QVariant m_editValue;
    bool m_editingValueModified;
    GridEditor* m_editor;
};

class QTITAN_EXPORT EditorValueToTextEventArgs : public BaseEventArgs
{
public:
    explicit EditorValueToTextEventArgs(GridEditorRepository* repository, const QVariant& value);
    GridEditorRepository* repository() const;
    const QVariant& value() const;
    const QString& text() const;
    void setText(const QString& text);
private:
    GridEditorRepository* m_repository;
    QVariant m_value;
    QString m_text;
};

class QTITAN_EXPORT CellButtonClickEventArgs : public BaseEventArgs
{
public:
    explicit CellButtonClickEventArgs(int index, GridTableColumn* column, const GridRow& gridRow);
    int buttonIndex() const;
    GridTableColumn* column() const;
    const GridRow& row() const;
private:
    int m_buttonIndex;
    GridTableColumn* m_column;
    GridRow m_row;
};

class QTITAN_EXPORT CellButtonEventArgs : public BaseEventArgs
{
public:
    explicit CellButtonEventArgs(const GridRow& gridRow, int columnIndex, int buttonIndex);
    ~CellButtonEventArgs() override;
    GridRow row() const;
    int columnIndex() const;
    QModelIndex modelIndex() const;
    int buttonIndex() const;
    bool isEnabled() const;
    void setEnabled(bool enabled);
private:
    GridCell m_cell;
    int m_buttonIndex;
    bool m_enabled;
};

class QTITAN_EXPORT GridCustomDrawEventArgs : public BaseEventArgs
{
public:
    explicit GridCustomDrawEventArgs(QPainter* p, GridCellButtonStyleOption* opt);
    QPainter* painter() const;
    GridCellButtonStyleOption* option() const;
private:
    QPainter* m_painter;
    GridCellButtonStyleOption* m_option;
};

class QTITAN_EXPORT GridColumnBase : public QObject
{
    Q_OBJECT
public:
    Q_PROPERTY(int index READ index)
    Q_PROPERTY(int visualIndex READ visualIndex WRITE setVisualIndex)
    Q_PROPERTY(QString caption READ caption WRITE setCaption)
    Q_PROPERTY(QString htmlCaption READ htmlCaption WRITE setHtmlCaption)
    Q_PROPERTY(bool captionVisible READ isCaptionVisible WRITE setCaptionVisible)
    Q_PROPERTY(QColor decorationColor READ decorationColor WRITE setDecorationColor)
    Q_PROPERTY(QColor backgroundColor READ backgroundColor WRITE setBackgroundColor)
    Q_PROPERTY(QColor textColor READ textColor WRITE setTextColor)
    Q_PROPERTY(QFont font READ font WRITE setFont)
    Q_PROPERTY(QIcon icon READ icon WRITE setIcon)
    Q_PROPERTY(int width READ width WRITE setWidth)
    Q_PROPERTY(int minWidth READ minWidth WRITE setMinWidth)
    Q_PROPERTY(int maxWidth READ maxWidth WRITE setMaxWidth)
    Q_PROPERTY(bool hidingEnabled READ isHidingEnabled WRITE setHidingEnabled)
    Q_PROPERTY(bool movingEnabled READ isMovingEnabled WRITE setMovingEnabled)
    Q_PROPERTY(bool menuButtonVisible READ isMenuButtonVisible WRITE setMenuButtonVisible)
public:
    GridColumnBase(GridViewBase* view, const QString& caption);
    ~GridColumnBase() override;
    int index() const;
    int visualIndex() const;
    void setVisualIndex(int visualIndex);
    const QString& caption() const;
    void setCaption(const QString& caption);
    const QString& htmlCaption() const;
    void setHtmlCaption(const QString& caption);
    void setCaptionVisible(bool visible);
    bool isCaptionVisible() const;
    const QString& toolTip() const;
    void setToolTip(const QString& toolTip);
    const QFont& font() const;
    void setFont(const QFont& font);
    Qt::Alignment textAlignment() const;
    void setTextAlignment(Qt::Alignment alignment);
    Qt::Alignment iconAlignment() const;
    void setIconAlignment(Qt::Alignment alignment);
    Qt::TextElideMode textElideMode() const;
    void setTextElideMode(Qt::TextElideMode mode);
    Qt::Orientation textOrientation() const;
    void setTextOrientation(Qt::Orientation orientation);
    void setIcon(const QIcon& icon);
    const QIcon& icon() const;
    void setIconApperance(Qtitan::IconApperance apperance); //Deprecated
    bool isVisible() const;
    void setVisible(bool visible);
    bool isShowingFirst() const;
    bool isShowingLast() const;
    const QColor& decorationColor() const;
    void setDecorationColor(const QColor& color);
    const QColor& backgroundColor() const;
    void setBackgroundColor(const QColor& color);
    QColor textColor() const;
    void setTextColor(const QColor& color);
    const QPen& pen() const;
    void setPen(const QPen& pen);
    GridViewBase* viewBase() const { return m_view; }
    QList<QAction *>& actionGroup();
    GridColumnEditor* columnEditor() const;
    void setColumnEditor(GridColumnEditor* editor);
    bool isHidingEnabled() const;
    void setHidingEnabled(bool enabled);
    bool isMovingEnabled() const;
    void setMovingEnabled(bool enabled);
    bool isHorSizingEnabled() const;
    void setHorSizingEnabled(bool enabled);
    bool autoWidth() const;
    void setAutoWidth(bool autoWidth);
    int width() const;
    void setWidth(int width);
    int minWidth() const;
    void setMinWidth(int min);
    int maxWidth() const;
    void setMaxWidth(int max);
    bool isMenuButtonVisible() const;
    void setMenuButtonVisible(bool visible);
    Qtitan::ItemPosition fixedKind() const; //Deprecated
    void setFixedKind(Qtitan::ItemPosition postion); //Deprecated
    Qtitan::ItemPosition fixedPosition() const;
    void setFixedPosition(Qtitan::ItemPosition postion);
protected:
    virtual void initialize();
    virtual void finalize();
    virtual int extraWidth() const;
    /*! \internal */
    virtual void initStyleOption(QStyleOptionHeader& styleOption) = 0;
    /*! \internal */
    virtual void click(QMouseEvent* e) = 0;
    /*! \internal */
    virtual QString getToolTipText() const = 0;
    bool m_visible;
    int m_listIndex;
    Qtitan::ItemPosition m_fixedPosition;
private:
    GridViewBase* m_view;
    QString m_caption;
    QString m_htmlCaption;
    bool m_captionVisible;
    QString m_toolTip;
    QIcon m_icon;
    QFont m_font;
    QPen m_pen;

    Qt::Alignment m_textAlignment;
    Qt::Alignment m_iconAlignment;
    Qt::TextElideMode m_textElideMode;
    Qt::Orientation m_textOrientation;
    QColor m_decorationColor;
    QList<QAction *> m_actionGroup;
    GridColumnEditor* m_columnEditor;
    bool m_isHidingEnabled;
    bool m_isMovingEnabled;
    bool m_isHorSizingEnabled;
    bool m_autoWidth;
    int m_minWidth; //In Pixels, without zoom factor
    int m_maxWidth; //In Pixels, without zoom factor
    bool m_menuButtonVisible;
    friend class GridColumnPrimitive;
    friend class DragColumnWidget;
    friend class GridViewBase;
    friend class GridTabColumnPrimitiveBase;
    friend class GridColumnHeaderItem;
};

class QTITAN_EXPORT GridColumn : public GridColumnBase
{
    Q_OBJECT
public:
    Q_PROPERTY(bool checkable READ isCheckable WRITE setCheckable)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY toggled)
    enum CellButtonIcon
    {
        ChoiceButtonIcon,
        SelectButtonIcon,
        ClearButtonIcon,
        TextButtonIcon
    };
    enum CellButtonActivatePolicy
    {
        FixedPolicy,
        FluentFixedPolicy,
        MouseOverPolicy,
        FluentMouseOverPolicy,
        FocusPolicy,
        FluentFocusPolicy
    };
    GridModelDataBinding* dataBinding() const;
    GridEditorRepository* editorRepository();
    void setEditorRepository(GridEditorRepository* repository);
    GridEditor::Type editorType() const;
    void setEditorType(GridEditor::Type type);
    Qtitan::SortOrder sortOrder() const;
    void setSortOrder(Qtitan::SortOrder order);
    bool isSortLocaleAware() const;
    void setSortLocaleAware(bool value);
    bool sortCaseSensitivity() const;
    void setSortCaseSensitivity(bool value);
    bool isSortEnabled() const;
    void setSortEnabled(bool enabled);
    bool isGroupSortEnabled() const;
    void setGroupSortEnabled(bool enabled);
    bool isGroupingEnabled() const;
    void setGroupingEnabled(bool enabled);
    bool isHidingOnGroupingEnabled() const;
    void setHidingOnGroupingEnabled(bool enabled);
    int groupIndex() const;
    void setGroupIndex(int groupIndex);
    bool isFilterButtonVisible() const;
    void setFilterButtonVisible(bool visible);
    const QString& filterButtonToolTip() const;
    void setFilterButtonToolTip(const QString& toolTip);
    void setFooterSummary(GridSummary::SummaryType type);
    void setGroupSummary(GridTableColumn* groupColumn, GridSummary::SummaryType type);
    void setDefaultGroupSummary(GridSummary::SummaryType type);
    int addButton(const QIcon& icon,
        Qtitan::ItemPosition position = Qtitan::AtEnd,
        CellButtonActivatePolicy policy = FixedPolicy,
        const QString& title = QString(),
        const QString& toolTip = QString(),
        int width = -1);
    int addButton(CellButtonIcon buttonIcon = SelectButtonIcon,
        Qtitan::ItemPosition position = Qtitan::AtEnd,
        CellButtonActivatePolicy policy = FixedPolicy,
        const QString& title = QString(),
        const QString& toolTip = QString(),
        int width = -1);
    bool removeButton(int index);
    int buttonCount() const;
    int rowSpan() const;
    void setRowSpan(int span);
    bool isCheckable() const;
    void setCheckable(bool checkable);
    bool isChecked() const;
    void showFilterPopup(const QPoint& p);
public Q_SLOTS:
    void setChecked(bool checked);
Q_SIGNALS:
    void buttonClicked(CellButtonClickEventArgs* args);
    void buttonStateChanged(CellButtonEventArgs* args);
    void toggled(bool checked);
protected:
    GridColumn(GridViewBase* view, int modelColumn, const QString& caption);
    ~GridColumn() override;
    int sortIndex() const;
    void setSortIndex(int sortIndex);
    void click(QMouseEvent* e) override;
    void initStyleOption(QStyleOptionHeader& styleOption) override;
    virtual void updateActions();
    void deleteFilterPopup();
    int extraWidth() const override;
    int extraCellWidth() const;
private:
    GridModelDataBinding* m_dataBinding;
    GridEditorRepository* m_editorRepository;
    GridEditor::Type m_editorType;
    bool m_filterEnabled;
    QString m_filterButtonToolTip;
    GridFilterValueCondition* m_filterCondition;
    GridColumnFilterPopup* m_filterPopup;
    QList<GridCellButtonInfo *> m_buttons;
    bool m_isSortLocaleAware;
    bool m_sortCaseSensitivity;
    bool m_isSortEnabled;
    bool m_isGroupSortEnabled;
    bool m_isGroupingEnabled;
    bool m_isHidingOnGroupingEnabled;
    bool m_checkable;
    bool m_checked;
    friend class GridViewBase;
    friend class GridViewPrimitiveBase;
    friend class GridDataRowPrimitive;
    friend class GridColumnFilterPopup;
    friend class GridTableColumnFilterButton;
    friend class GridRowLayoutItem;
    friend class GridTableColumnMenuButton;
    friend class GridTableColumnPrimitive;
};

class QTITAN_EXPORT GridViewOptionsAbstract : public QObject
{
public:
    enum Changes
    {
        All = 0,
        PaletteChanged,
        StyleChanged,
        FontChanged,
    };
    GridViewOptionsAbstract(GridViewBase* view);
    ~GridViewOptionsAbstract() override;
protected:
    virtual void updateOptions(GridViewOptionsAbstract::Changes changes) = 0;
protected:
    GridViewBase* view() const;
    GridViewBase* m_view;
    friend class GridBase;
};

class QTITAN_EXPORT GridViewBase: public QObject
{
    Q_OBJECT
public:
    enum ActionType
    {
        ExpandAllAction = 0,
        CollapseAllAction,
        SortNoneAction,
        SortAscendingAction,
        SortDescendingAction,
        HideColumnAction,
        GroupByColumnAction,
        GroupByBoxAction,
        FieldChooserAction,
        FooterAction,
        GroupFootersAction,
        AlignmentGroupAction,
        AlignLeftAction,
        AlignRightAction,
        AlignCenterAction,
        FilterAction,
        FilterEditorAction,
        FindAction,
        FindNextAction,
        FindPreviousAction,
        ZoomInAction,
        ZoomOutAction,
        DeleteRowAction,
        BestFitAction,
        CopyAction,
        PasteAction
    };

    enum GridViewState
    {
        NoChanges = 0x0000,
        ColumnsChanged = 0x0001,
        ControllerChanged = 0x0002,
        RequestUpdateLayout = 0x0004,
        GroupExpanded = 0x0008,
        GroupCollapsed = 0x0010,
        FocusChanged = 0x0020,
        RESERVEDFLAG0 = 0x0040,
        RESERVEDFLAG1 = 0x0080,
        ViewDestroying = 0x0100,
    };
    Q_DECLARE_FLAGS(GridViewStates, GridViewState)
public:
    GridColumnBase* addColumn(const QString& modelColumnName, const QString& caption = QString());
    GridColumnBase* addColumn(int modelColumn, const QString& caption = QString());
    int getColumnCount() const;
    GridColumnBase* getColumn(int index) const;
    GridColumnBase* getColumnByModelColumn(int modelColumn) const;
    GridColumnBase* getColumnByModelColumnName(const QString& modelColumnName) const;
    GridColumnBase* getColumnByDataBinding(GridModelDataBinding* dataBinding) const;
    GridColumnBase* getColumnByCaption(const QString& caption) const;

    GridColumnBase* getPrevious(const GridColumnBase* column) const;
    GridColumnBase* getNext(const GridColumnBase* column) const;
    bool removeColumn(int index);

    int groupColumnCount() const;
    GridColumnBase* groupColumnByIndex(int groupIndex) const;
    void clearGrouping();
    GridModelDataBinding* getDataBinding(const GridColumnBase* columnBase) const;
    virtual void beginUpdate();
    virtual void endUpdate();
    bool isUpdating() const;
    void requestUpdateLayout();
    GridBase* grid() const;
    GridModelController* modelController() const;
    bool showEditor(GridEditor::ActivationPolicyFlag activationPolicy = GridEditor::NotActivate);
    bool closeEditor();
    void hideEditor();
    bool postEditor();
    bool validateEditor();
    bool isEditing() const;
    GridEditor* activeEditor() const;
    bool isModified() const;
    bool showNewRowEditor();
    bool closeNewRowEditor();
    void hideNewRowEditor();
    bool isNewRowEditing() const;
#ifndef QTITAN_NO_PRINTSUPPORT
    void print(QPrinter* printer);
#endif
    QAbstractItemModel* model() const;
    void setModel(QAbstractItemModel* model, const QModelIndex& rootIndex = QModelIndex());
    GridFilter* filter() const;
    virtual void addColumns();
    void removeColumns();
    GridRow focusedRow() const;
    int focusedRowIndex() const;
    int focusedColumnIndex() const;
    bool setCellFocus(int rowIndex, int columnIndex, Qt::KeyboardModifiers modifiers = Qt::NoModifier, const GridEditor::ActivationPolicyFlag activationPolicy = GridEditor::NotActivate);
    bool setFocusedRowIndex(int rowIndex, Qt::KeyboardModifiers modifiers = Qt::NoModifier, GridEditor::ActivationPolicyFlag activationPolicy = GridEditor::NotActivate);
    bool setFocusedColumnIndex(int columnIndex, Qt::KeyboardModifiers modifiers = Qt::NoModifier, GridEditor::ActivationPolicyFlag activationPolicy = GridEditor::NotActivate);
    GridRow getRow(const QModelIndex& index) const;
    GridRow getRow(int rowIndex) const;
    int getRowCount() const;
    bool removeRow(const GridRow& row);
    bool removeRows(const GridRow& row, int count);
    bool removeRowByIndex(int rowIndex);
    bool removeRowsByIndex(int rowIndex, int count);
    void selectRow(int rowIndex, const Qtitan::SelectionOperation& operation = Qtitan::Select);
    void selectRowRange(int firstRowIndex, int lastRowIndex, const Qtitan::SelectionOperation& operation = Qtitan::Select);
    void selectRange(int firstRowIndex, int lastRowIndex,
        int firstColumnIndex, int lastColumnIndex,
        const Qtitan::SelectionOperation& operation = Qtitan::Select);
    void selectAll();
    void deselectAll();
    GridSelection* selection() const;

    virtual void navigatePageUp(Qt::KeyboardModifiers modifiers = Qt::NoModifier);
    virtual void navigatePageDown(Qt::KeyboardModifiers modifiers = Qt::NoModifier);
    virtual void navigateTab(Qt::KeyboardModifiers modifiers = Qt::NoModifier);
    virtual void navigateBacktab(Qt::KeyboardModifiers modifiers = Qt::NoModifier);

    virtual void navigateUp(Qt::KeyboardModifiers modifiers = Qt::NoModifier) = 0;
    virtual void navigateDown(Qt::KeyboardModifiers modifiers = Qt::NoModifier) = 0;
    virtual void navigateLeft(Qt::KeyboardModifiers modifiers = Qt::NoModifier) = 0;
    virtual void navigateRight(Qt::KeyboardModifiers modifiers = Qt::NoModifier) = 0;

    void scrollToIndex(const QModelIndex& index, bool topPosition = true);
    bool isRowShowing(const GridRow& row) const;
    void scrollToRow(const GridRow& row, bool firstPosition = true);
    void setPreviewRowExpanded(const GridRow& row, bool expanded = true);
    bool isPreviewRowExpanded(const GridRow& row) const;
    QScrollBar* verticalScrollBar() const;
    QScrollBar* horizontalScrollBar() const;
    void find(const QString& text, Qt::CaseSensitivity caseSensitivity = Qt::CaseInsensitive, bool filter = false);
    void findClear();
    void addToolWidget(QWidget* widget);
public:
    typedef QList<GridColumnBase *> GridColumns;
    GridViewBase(GridBase* grid);
    ~GridViewBase() override;
    GridViewOptions& options() const;
    virtual QFont getColumnFont(const GridColumnBase* column) const;
    virtual QPen getColumnPen(const GridColumnBase* column) const;
    virtual int getColumnHeight(const GridColumnBase* column) const;
    const GridColumns& groups() const { return m_groups; }
    GridViewPrimitiveBase* layout() const;
    QHash<ActionType, QAction*>& actions();
    virtual GridColumn* getFirstColumn() const;
    virtual GridColumn* getLastColumn() const;
    virtual GridColumn* getNextColumn(const GridColumn* anchor) const;
    virtual GridColumn* getPrevColumn(const GridColumn* anchor) const;
    bool isColumnVisible(const GridColumnBase* column) const;
    void showSummaryContextMenu(const QPoint& pos);
protected:
    virtual bool hasVisibleParent(const GridColumnBase* column) const;
    /*! \internal */
    virtual GridColumnBase* createColumn(int modelColumn, const QString& caption) = 0;
 
    void doNavigatePrevColumn(Qt::KeyboardModifiers modifiers = Qt::NoModifier);
    void doNavigateNextColumn(Qt::KeyboardModifiers modifiers = Qt::NoModifier);
    void doNavigatePrevRow(Qt::KeyboardModifiers modifiers = Qt::NoModifier);
    void doNavigateNextRow(Qt::KeyboardModifiers modifiers = Qt::NoModifier);

    virtual void initialize();
    virtual void finalize();
    static void destroyView(GridViewBase* view);
    virtual void updateControllerModel();

    GridEditorRepository* createEditorRepository(const GridColumn* column);
    virtual int getVisualIndex(const GridColumnBase* columnBase) const;
    virtual void setVisualIndex(const GridColumnBase* columnBase, int visualIndex);
    virtual int getColumnIndex(const GridColumnBase* columnBase) const;
    int getColumnSortIndex(const GridColumnBase* columnBase) const;
    void setColumnSortIndex(const GridColumnBase* columnBase, int sortIndex);
    Qtitan::SortOrder getColumnSortOrder(const GridColumnBase* columnBase) const;
    void setColumnSortOrder(GridColumnBase* columnBase, Qtitan::SortOrder order, bool caseSensitivity, bool localeAware);
    void clearSorting();
    int columnGroupIndex(const GridColumnBase* columnBase) const;
    void setColumnGroupIndex(GridColumnBase* columnBase, int groupIndex, bool caseSensitivity, bool localeAware);
    virtual Qtitan::ItemPosition getColumnFixedPosition(const GridColumnBase* columnBase) const;
    virtual void setColumnFixedPosition(GridColumnBase* columnBase, Qtitan::ItemPosition position);
    virtual int getColumnRowIndex(const GridColumn* column) const;
    virtual void setColumnVisible(GridColumnBase* columnBase, bool visible);
    virtual void raiseError(const QString& error, const QString& description);
    virtual void columnCreated(GridColumnBase* column);
    virtual void columnDestroying(GridColumnBase* column);
    virtual void columnWidthChanged(GridColumnBase* column);

    virtual bool checkMove(const GridColumnBase* columnBase) const;
    virtual bool checkRemove(const GridColumnBase* columnBase) const;
    virtual bool checkGrouping(const GridColumnBase* columnBase) const;
 
    void createActions();
    void removeActions();
    void setActionIcons();
    int actualWidth() const;
protected:
#ifndef QTN_NOUSE_XML_MODULE
    bool saveToXML(IXmlStreamWriter* xmlwriter, GridBase::SaveOption option);
    bool loadFromXML(IXmlStreamReader* xmlreader);
    virtual bool saveLayoutToXML(IXmlStreamWriter* xmlwriter, GridBase::SaveOption option);
    virtual bool loadLayoutFromXML(IXmlStreamReader* xmlreader);
    bool saveMiscToXML(IXmlStreamWriter* xmlwriter, GridBase::SaveOption option);
    bool loadMiscFromXML(IXmlStreamReader* xmlreader);
    virtual bool saveTableColumnLayout(const GridColumn* column, IXmlStreamWriter* xmlwriter);
    virtual bool loadTableColumnLayout(GridColumn* column, IXmlStreamReader* xmlreader);
    bool loadColumnBaseLayout(GridColumnBase* column, IXmlStreamReader* xmlreader);
    bool saveColumnBaseLayout(const GridColumnBase* column, IXmlStreamWriter* xmlwriter);
    bool isDestroying() const;
#endif
    void addTextToMimeData(QMimeData * mimeData, const QModelIndexList& indexes);
    void showRowOnScreen(int oldRowIndex, int newRowIndex);
    /*! \internal */
    virtual void showColumnOnScreen(int oldColumnIndex, int columnIndex) = 0;
    /*! \internal */
    virtual void updateOptions(GridViewOptionsAbstract::Changes changes);
    virtual GridViewPrimitiveBase* createLayout();
protected:
    virtual void focusInEvent(QFocusEvent *);
    virtual void focusOutEvent(QFocusEvent *);
protected:
    virtual bool hasGroupingIndent(const GridColumnBase* column) const;
    void controllerChanging();
    void controllerChanged(GridModelController::Changes changes);
    void changeGrouping(GridColumnBase* columnBase, int groupIndex, bool caseSensitivity, bool localeAware);
    bool checkActivationEditorPolicy(GridEditor::ActivationPolicyFlag activationPolicy);
    bool showEditorInternal(GridEditor::ActivationPolicyFlag activationPolicy);
    bool closeEditorInternal();
    void cancelEditing();
    void updateFocusedGP();
    void applyChanges(GridModelController::Changes controllerChanges, GridViewStates viewStates);
    void markColumnsChanged();
    void resetEditor(const GridColumn* column);
    void editorRepositoryChanged(GridEditorRepository* repository);
    void textAlignmentChanged(GridColumnBase* columnBase);
    QMenu* createSummaryContextMenu(QHash<GridSummary::SummaryType, QAction*>& summaryActions) const;
    void selectCurrentRanges(const SelectionRanges& ranges, const Qtitan::SelectionOperation& operation);
    void selectColumnRange(const GridRow& firstRow, const GridRow& lastRow, const QList<GridColumn *>& columns, const Qtitan::SelectionOperation& operation);
    void removeSelectedRows();
    bool removeModelRows(const QModelIndex& parent, QList<int>& modelRows);
    bool removeModelIndexes(const QModelIndexList& indexes);
    GridColumns m_columnslist;
    GridColumns m_groups;
    GridViewStates m_viewStates;
    GridViewStates m_contextStates;
    GridCell m_oldFocusCell;
    QHash<ActionType, QAction*> m_actions;
    QList<GridFieldChooserProvider *> m_fieldProviders;
    struct EditContext
    {
        GridPersistentRow* persistentRow;
        GridEditor* editor;
        GridTableCellPrimitive* cellGP;
        bool changed;
        EditContext() : persistentRow(Q_NULL), editor(Q_NULL), cellGP(Q_NULL), changed(false) {}
    };
    EditContext m_editContext;
    CellMouseClickHandler* m_clickHandler;
    GridViewSelectionHandler* m_selectionHandler;
    bool m_isNewRowModify;
    GridViewOptions* m_options;
    GridViewPrimitiveBase* m_viewPrimitive;
private Q_SLOTS:
    void slot_removeRow();
    void sortNone();
    void sortAscending();
    void sortDescending();
    void hideColumn();
    void groupByColumn();
    void alignLeftAct();
    void alignRightAct();
    void alignCenterAct();
    void groupByBox();
    void showHideFooter();
    void showHideGroupFooters();
public Q_SLOTS:
    void expandAll();
    void collapseAll();
#ifndef QTITAN_NO_PRINTSUPPORT
    void printAreaRequested(QPrinter *printer);
#endif
    void printPreview();
    void zoomIn();
    void zoomOut();
    void showFieldChooser();
    void hideFieldChooser();
    bool isFieldChooserVisible() const;
    void showFilterPanel();
    void hideFilterPanel();
    bool isFilterPanelVisible() const;
    void showFindPanel(bool filterActive = false);
    void hideFindPanel(bool cancel = false);
    bool isFindPanelVisible() const;
    void findNext();
    void findPrevious();
    void executeFilterDialog();
    void showFilterEditor();
    void copy();
    void paste();
    void bestFit(Qtitan::BestFitMode mode = Qtitan::FitToHeaderAndViewContent);
    void showContextMenu(const QPoint& pos);
private:
    void showFilterDialog(int currentColumnIndex);
    void destroyFilterDialog();

    void summaryNone(GridSummaryCellPrimitive* cell);
    void summarySum(GridSummaryCellPrimitive* cell);
    void summaryMin(GridSummaryCellPrimitive* cell);
    void summaryMax(GridSummaryCellPrimitive* cell);
    void summaryCount(GridSummaryCellPrimitive* cell);
    void summaryAvg(GridSummaryCellPrimitive* cell);
    GridBase* m_grid;
    GridModelController* m_modelController;
    FilterDialog* m_filterDlg;
    GraphicPrimitive* m_contextHit;
Q_SIGNALS:
    void columnClicked(ColumnClickEventArgs* args);
    void rowClicked(RowClickEventArgs* args);
    void rowDblClicked(RowClickEventArgs* args);
    void cellClicked(CellClickEventArgs* args);
    void cellDblClicked(CellClickEventArgs* args);
    void summaryCalculated();
    void contextMenu(ContextMenuEventArgs* args);
    void error(ErrorEventArgs* args);
    void columnsUpdated();
    void columnMoved(const GridColumnBase* column, int fromVisualIndex);
    void columnVisibleChanged(GridColumnBase* column, bool visible);
    void groupExpanding(GridModelGroup* group, bool& allow);
    void groupExpanded(GridModelGroup* group);
    void groupCollapsing(GridModelGroup* group, bool& allow);
    void groupCollapsed(GridModelGroup* group);
    void rowRemoving(RowRemovingEventArgs* args);
    void filterActivated();
    void filterDeactivated();
    void columnFilterMenuCreating(ColumnFilterMenuArgs* args);
    void columnFilterMenuCreated(ColumnFilterMenuArgs* args);
    void focusRowChanged(int oldRowIndex, int rowIndex);
    void focusColumnChanged(int oldColumnIndex, int columnIndex);
    void editorRepositoryCreated(const GridColumn* column, GridEditorRepository* repository);
    void editorCreated(GridEditor* editor);
    void editorDestroying(GridEditor* editor);
    void editorModifying(GridEditor* editor);
    void editorEditModeChanged(GridEditor* editor);
    void editorUpdated(GridEditor* editor);
    void editorStarting(EditorEventArgs* args);
    void editorStarted(EditorEventArgs* args);
    void editorStoping(EditorEventArgs* args);
    void editorStoped(EditorEventArgs* args);
    void editorValidating(EditorValidationEventArgs* args);
    void editorValueToText(EditorValueToTextEventArgs* args);
    void relationConnecting(RelationEventArgs* args);
    void startDragDrop(DragArgs* args);
    void endDragDrop(DragArgs* args);
    void checkDragDrop(DragDropArgs* args);
    void dragDrop(DragDropArgs* args);
    void newRowEditorClicked(NewRowEventArgs* args);
    void startGrouping(ColumnGroupArgs* args);
    void groupingChanged();
    void sortingChanged();
    void selectionChanged(GridSelection* selection, GridSelection* oldSelection);
    void zoomFactorChanged(double factor);
    void zoomChanged(int value);

    void summaryFooterTextChanging(SummaryTextEventArgs* args);
    void summaryGroupTextChanging(SummaryGroupTextEventArgs* args);

    void previewLinkActivated(PreviewRowLinkEventArgs* args);
    void columnLinkActivated(ColumnLinkEventArgs* args);
    void editorLinkActivated(EditorLinkEventArgs* args);

    void previewRowChanged(PreviewRowArgs* args);

    friend class GridBase;
    friend class GridColumnBase;
    friend class GridColumn;
    friend class GridColumnPrimitive;
    friend class GridFieldChooserPrimitive;
    friend class GridTableDragColumnObject;
    friend class GridViewOptions;
    friend class GridEditorBase;
    friend class GridEditorRepository;
    friend class GridSummaryLayoutEngine;
    friend class GridTableSummaryLayoutEngine;
    friend class GridCardSummaryLayoutEngine;
    friend class GridThemeManager;
    friend class GridFieldChooserColumnProvider;
    friend class GridFieldChooserCardColumnProvider;
    friend class GridViewPrimitiveBase;
    friend class GridRowLayoutItem;
    friend class GridTableRowLayoutItem;
    friend class GridTableCellPrimitiveAbstract;
    friend class GridTableCellPrimitive;
    friend class CellMouseClickHandler;
    friend class GridViewSelectionObject;
    friend class GridCellDragObject;
    friend class GridTableViewSelectionObject;
    friend class GridColumnFilterPopup;
    friend class GridColumnFilterPopupWidget;
    friend class GridColumnCustomizationBar;
    friend class GridViewOptionsAbstract;
    friend class GridViewport;
};

class QTITAN_EXPORT GridViewOptions: public GridViewOptionsAbstract
{
    Q_OBJECT
public:
    enum GroupSummaryPlace
    {
        SummaryHidden,
        SummaryRow,
        SummaryRowPlus,
        SummaryRowFooter
    };

    enum RowStyle
    {
        RowStyleNormal,
        RowStyleOffice
    };

    enum PreviewRowExpandStyle
    {
        PreviewKeepExpanded,
        PreviewExpandTextButton,
        PreviewExpandButton
    };

    enum SelectionPolicy
    {
        IgnoreSelection,
        RowSelection,
        CellSelection,
        MultiRowSelection,
        MultiCellSelection
    };

    GridViewOptions(GridViewBase* view);
    ~GridViewOptions() override;
    bool showWaitCursor();
    void setShowWaitCursor(bool show);
    Qtitan::ScrollBarsMode scrollBars() const;
    void setScrollBars(Qtitan::ScrollBarsMode mode);
    bool groupsHeader() const;
    void setGroupsHeader(bool groupsHeader);
    Qtitan::ScrollItemStyle scrollRowStyle() const;
    void setScrollRowStyle(Qtitan::ScrollItemStyle style);
    void setScrollBarsTransparent(bool transparent);
    bool isScrollBarsTransparent() const;
    RowStyle rowStyle() const;
    void setRowStyle(RowStyle style);
    bool columnAutoScroll() const;
    void setColumnAutoScroll(bool autoScroll);
    bool rowsAutoScroll() const;
    void setRowsAutoScroll(bool autoScroll);
    Qtitan::LinesStyle gridLines() const;
    void setGridLines(Qtitan::LinesStyle lines);
    QColor gridLineColor() const;
    void setGridLineColor(const QColor& color);
    int gridLineWidth() const;
    void setGridLineWidth(int width);
    QPen gridLinePen() const;
    void setGridLinePen(const QPen& pen);
    QBrush gridLineBrush() const;
    void setGridLineBrush(const QBrush& brush);
    const QFont& columnFont() const;
    void setColumnFont(const QFont& font);
    int columnHeight() const;
    void setColumnHeight(int height);
    const QPen& columnPen() const;
    void setColumnPen(const QPen& pen);
    int cellHeight() const;
    void setCellHeight(int height);
    int cellWidth() const;
    void setCellWidth(int width);
    const QPalette& cellPalette() const;
    void setCellPalette(const QPalette& palette);
    const QFont& cellFont() const;
    void setCellFont(const QFont& font);
    QFont groupRowFont(int depth = -1) const;
    void setGroupRowFont(const QFont& font, int depth = -1);
    bool isSortEnabled() const;
    void setSortEnabled(bool enabled);
    bool isGroupSortEnabled() const;
    void setGroupSortEnabled(bool enabled);
    bool modelDecoration() const;
    void setModelDecoration(bool enabled);
    double selectedDecorationOpacity() const;
    void setSelectedDecorationOpacity(double opacity);
    bool rubberBandSelection() const;
    void setRubberBandSelection(bool enabled);
    int borderWidth() const;
    void setBorderWidth(int width);
    QMargins borderMargins() const;
    void setBorderMargins(const QMargins& margins);
    const QColor& borderColor() const;
    void setBorderColor(const QColor& color);
    bool borderStyled() const;
    void setBorderStyled(bool styled);
    QBrush groupsHeaderBrush() const;
    void setGroupsHeaderBrush(const QBrush& brush);
    QPen groupsHeaderBorderPen() const;
    void setGroupsHeaderBorderPen(const QPen& pen);
    const QColor& groupsHeaderColor() const;
    void setGroupsHeaderColor(const QColor& color);
    QColor groupsHeaderTextColor() const;
    void setGroupsHeaderTextColor(const QColor& color);
    QFont groupsHeaderTextFont() const;
    void setGroupsHeaderTextFont(const QFont& font);
    int groupsHeaderHeight() const;
    void setGroupsHeaderHeight(int height);
    const QString& groupsHeaderText() const;
    void setGroupsHeaderText(const QString& text);
    QColor backgroundColor() const;
    void setBackgroundColor(const QColor& color);
    bool isTransparentBackground() const;
    void setTransparentBackground(bool transparent);
    bool isFilterEnabled() const;
    void setFilterEnabled(bool enabled);
    bool filterAutoHide() const;
    void setFilterAutoHide(bool autoHide);
    int filterPanelHeight() const;
    void setFilterPanelHeight(int height);
    bool allowFilterEditor() const;
    void setAllowFilterEditor(bool allow);
    const QString& findPanelPlaceholderText() const;
    void setFindPanelPlaceholderText(const QString& text);
    bool columnFilterPopupStyled() const;
    void setColumnFilterPopupStyled(bool styled);
    QPen columnFilterPopupBorder() const;
    void setColumnFilterPopupBorder(const QPen& border);

    //Drag-drop options
    bool dragEnabled() const;
    void setDragEnabled(bool enabled);
    bool dropEnabled() const;
    void setDropEnabled(bool enabled);
    Qt::DropActions supportedDropActions() const;
    void setSupportedDropActions(Qt::DropActions actions);
    QAbstractItemView::DragDropMode dragDropMode() const;
    void setDragDropMode(QAbstractItemView::DragDropMode mode);
    bool modelItemsDragEnabled() const;
    void setModelItemsDragEnabled(bool enabled);

    bool zoomEnabled() const;
    void setZoomEnabled(bool enabled);
    double zoomFactor() const;
    void setZoomFactor(double factor);
    bool isZoomIndicatorActive() const;
    void setZoomIndicatorActive(bool active);
    bool cellButtonAutoRaise() const;
    void setCellButtonAutoRaise(bool b);
    int cellButtonWidth() const;
    void setCellButtonWidth(int width);
    bool autoCreateColumns() const;
    void setAutoCreateColumns(bool autoCreate);
    bool isMainMenuDisabled() const;
    void setMainMenuDisabled(bool disabled);
    bool isSummaryMenuDisabled() const;
    void setSummaryMenuDisabled(bool disabled);
    bool isFieldChooserEnabled() const;
    void setFieldChooserEnabled(bool enabled);
    bool isFindEnabled() const;
    void setFindEnabled(bool enabled);
    const QStringList& findColumnList() const;
    void setFindColumnList(const QStringList& list);
    SelectionPolicy selectionPolicy() const;
    void setSelectionPolicy(SelectionPolicy policy);
    bool isMultiSelect() const;
    Qtitan::ItemPosition newRowPlace() const;
    void setNewRowPlace(Qtitan::ItemPosition place);
    const QString& newRowText() const;
    void setNewRowText(const QString& text);
    bool alternatingRowColors() const;
    void setAlternatingRowColors(bool alternating);
    bool focusFrameEnabled() const;
    void setFocusFrameEnabled(bool enabled);
    int groupRowHeight() const;
    void setGroupRowHeight(int height);
    QPalette groupPalette(int depth) const;
    void setGroupPalette(int depth, const QPalette& palette);
    bool isFooterSummaryVisible() const;
    void setFooterSummaryVisible(bool visible);
    GroupSummaryPlace groupSummaryPlace() const;
    void setGroupSummaryPlace(GroupSummaryPlace place);
    bool isColumnHidingEnabled() const;
    void setColumnHidingEnabled(bool enabled);
    bool isColumnMovingEnabled() const;
    void setColumnMovingEnabled(bool enabled);
    bool isLastColumnMovingEnabled() const;
    void setLastColumnMovingEnabled(bool enabled);
    bool isColumnHidingOnGroupingEnabled() const;
    void setColumnHidingOnGroupingEnabled(bool enabled);
    bool isGroupingEnabled() const;
    void setGroupingEnabled(bool enabled);
    void setRowRemoveEnabled(bool enabled);
    bool rowRemoveEnabled() const;
    int keepGroupLevelExpanded() const;
    void setGroupKeepLevelExpanded(int level);
    bool keepFocusedRow() const;
    void setKeepFocusedRow(bool keep);
    bool fastScrollEffect() const;
    void setFastScrollEffect(bool enabled);
    bool isFocusFollowsMouse() const;
    void setFocusFollowsMouse(bool enabled);
    bool isPreviewRowEnabled() const;
    void setPreviewRowEnabled(bool enabled);
    PreviewRowExpandStyle previewRowExpandStyle() const;
    void setPreviewRowExpandStyle(PreviewRowExpandStyle style);
    int previewRowHeight() const;
    void setPreviewRowHeight(int height);
    const QString& previewRowText() const;
    void setPreviewRowText(const QString& text);
    void setPreviewExpandButtonVisible(bool visible);
    Qtitan::HighlightEffect newRowHighlightEffect() const;
    void setNewRowHighlightEffect(Qtitan::HighlightEffect effect);
    int newRowFlashInterval() const;
    void setNewRowFlashInterval(int interval);
    double newRowOpacity() const;
    void setNewRowOpacity(double opacity);
    bool showFocusDecoration() const;
    void setShowFocusDecoration(bool value);
    bool rowAutoHeight() const;
    void setRowAutoHeight(bool autoHeight);
    bool columnHeaderHints() const;
    void setColumnHeaderHints(bool headerHints);
    bool isGestureEnabled() const;
    void setGestureEnabled(bool enabled);
protected:
    void updateOptions(GridViewOptionsAbstract::Changes changes) override;
protected:
    bool m_showWaitCursor;
    Qtitan::ScrollBarsMode m_scrollBarsMode;
    bool m_groupsHeader;
    Qtitan::ScrollItemStyle m_scrollRowStyle;
    RowStyle m_rowStyle;
    bool m_columnAutoScroll;
    bool m_rowsAutoScroll;
    Qtitan::LinesStyle m_gridLines;
    QPen m_gridLinePen;
    int m_columnHeight;
    QFont m_columnFont;
    QPen m_columnPen;
    int m_cellWidth;
    int m_cellHeight;
    QFont m_cellFont;
    QHash<int, QFont> m_groupRowFont; 
    bool m_isSortEnabled;
    bool m_isGroupSortEnabled;
    bool m_modelDecoration;
    double m_selectedDecorationOpacity;
    bool m_rubberBandSelection;
    QColor m_borderColor;
    QBrush m_groupsHeaderBrush;
    QPen m_groupsHeaderBorderPen;
    QColor m_groupsHeaderTextColor;
    QFont m_groupsHeaderTextFont;
    int m_groupsHeaderHeight;
    QString m_groupsHeaderText;
    bool m_transparent;
    bool m_filterEnabled;
    int m_filterPanelHeight;
    bool m_allowFilterEditor;
    QString m_findPanelPlaceholderText;
    bool m_columnFilterPopupStyled;
    QPen m_columnFilterPopupBorder;
    bool m_dragEnabled;
    QAbstractItemView::DragDropMode m_dragDropMode;
    Qt::DropActions m_supportedDropActions;
    bool m_modelItemsDragEnabled;
    bool m_zoomEnabled;
    double m_zoomFactor;
    bool m_zoomIndicatorActive;
    bool m_cellButtonAutoRaise;
    int m_cellButtonWidth;
    bool m_autoCreateColumns;
    bool m_mainMenuDisabled;
    bool m_summaryMenuDisabled;
    bool m_fieldChooserEnabled;
    bool m_findEnabled;
    QStringList m_findColumnList;
    SelectionPolicy m_selectionPolicy;
    Qtitan::ItemPosition m_newRowPlace;
    QString m_newRowText;
    bool m_alternatingRowColors;
    bool m_focusFrameEnabled;
    int m_groupRowHeight;
    QHash<int, QPalette> m_groupPalette;
    bool m_footerSummaryVisible;
    GroupSummaryPlace m_groupSummaryPlace;
    bool m_columnHidingEnabled;
    bool m_columnMovingEnabled;
    bool m_lastColumnMovingEnabled;
    bool m_columnHidingOnGroupingEnabled;
    bool m_groupingEnabled;
    bool m_rowRemoveEnabled;
    int m_keepGroupLevelExpanded;
    bool m_keepFocusedRow;
    bool m_fastScrollEffect;
    bool m_focusFollowsMouse;
    bool m_previewRowEnabled;
    PreviewRowExpandStyle m_previewRowExpandStyle;
    int m_previewRowHeight;
    QString m_previewRowText;
    Qtitan::HighlightEffect m_newRowHighlightEffect;
    int m_newRowFlashInterval;
    double m_newRowOpacity;
    bool m_showFocusDecoration;
    bool m_rowAutoHeight;
    bool m_columnHeaderHints;
    bool m_gestureEnabled;
    friend class GridBase;
    friend class GridViewBase;
};


extern QFont qtn_font_apply_scale(const QFont& font, double factor);
extern QSize qtn_size_apply_scale(const QSize& size, double factor);
extern void qtn_draw_path(QPainter& painter, QPainterPath& path, const QBrush& background, const QPen& border, bool shadeGradient);
extern QGradient qtn_create_gradient(const QColor& color, const QRect& rect);
extern bool qtn_xmlstring_toBool(const QStringSubset& s);
extern bool qtn_xmlstring_equal(const QStringSubset& s1, const QString& s2);
extern bool QTITAN_EXPORT qtn_qvariant_to_pixmap(const QVariant& v, QPixmap& pixmap);
extern QPixmap QTITAN_EXPORT qtn_variant_to_pixmap(const QVariant& v);
extern QVariant qtn_pixmap_to_qvariant(int typeId, const QPixmap& pixmap);


QTITAN_END_NAMESPACE

#endif //QTN_GRIDBASE_H

