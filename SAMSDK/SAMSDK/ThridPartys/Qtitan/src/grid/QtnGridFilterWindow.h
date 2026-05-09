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

#ifndef QTN_GRID_FILTER_GRAPHICS_H
#define QTN_GRID_FILTER_GRAPHICS_H

#include <QDialog>
#include <QRadioButton>
#include <QDialogButtonBox>
#include <QFormLayout>

#include "QtnGridFilter.h"
#include "QtnGridGraphics.h"
#include "QtnGridTableViewPrivate.h"
#include "QtnGridControls.h"

QTITAN_BEGIN_NAMESPACE

class GridEditorWidgetContainer;
class FilterEditorGroupWidget;
class FilterEditorValueWidget;
class Grid;

class GridFilterWindow: public GraphicControl
{
public:
    GridFilterWindow(QWidget* parent, GridViewBase* view);
    virtual ~GridFilterWindow();
private:
    GridViewBase* m_viewBase;
};

class GridFilterArea: public ScrollableGraphicPrimitive
{
public:
    GridFilterArea(GridFilterWindow* window, GridFilter* filter);
    virtual ~GridFilterArea();
protected:
private:
    GridFilter* m_filter;
};

class GridColumnFilterPopup: public EditorPopup
{
    Q_OBJECT
    Q_PROPERTY(bool styled READ styled WRITE setStyled)
    Q_PROPERTY(QColor borderColor READ borderColor WRITE setBorderColor)
    Q_PROPERTY(int borderSize READ borderSize WRITE setBorderSize)
    Q_PROPERTY(int borderStyle READ borderStyle WRITE setBorderStyle)
public:
    GridColumnFilterPopup(QWidget* parent, GridColumn* column);
    virtual ~GridColumnFilterPopup();
    GridColumn* column();
    void setCustomFilter();
    void setBlanksFilter();
    void setNoBlanksFilter();
    void okClick() override;
    void cancelClick() override;
    bool styled() const;
    void setStyled(bool styled);
    QColor borderColor() const;
    void setBorderColor(const QColor& color);
    int borderSize() const;
    void setBorderSize(int size);
    int borderStyle() const;
    void setBorderStyle(int style);
    QAbstractItemModel* model();
    void updateModel();
protected:
    bool hasCondition() const;
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void showEvent(QShowEvent *) override;
    QIcon getButtonIcon(EditorPopup::Buttons button) override;
private Q_SLOTS:
    void selectionChanged(GridSelection* selection, GridSelection* oldSelection);
private:
    void updateMask(const QSize& size);
    void fillBackground(const QBrush& background, QPixmap& bg, bool shadeGradient);
    QPen borderPen() const;
    QAbstractItemModel* createModel();
    QList<GridFilterValueCondition*> findConditions();
    GridViewBase* m_view;
    GridColumn* m_column;
    QPixmap m_bg;
    bool m_styled;
    QColor m_borderColor;
    int m_borderSize;
    int m_borderStyle;
};

class GridColumnFilterPopupWidget: public QWidget
{
    Q_OBJECT
public:
    GridColumnFilterPopupWidget(QWidget* parent, GridColumn* column, QAbstractItemModel* model);
    GridViewBase* getGridView();
 private:
    GridColumn* m_column;
    Grid* m_valuesGrid;
public Q_SLOTS:
    void selectBlanksClicked();
    void selectNoBlanksClicked();
    void selectClicked();
    void unselectClicked();
    void customClicked();
    void editorCreated(GridEditor* editor);
};

class FilterEditor : public QWidget
{
    Q_OBJECT
public:
    FilterEditor(GridViewBase* view, QWidget* parent);
    virtual ~FilterEditor();
    GridFilter* filter() const;
    GridViewBase* view() const;
    const QColor& operatorColor() const;
    void setOperatorColor(const QColor& color);
    virtual QSize sizeHint() const;
    void updateLayout();
    GridFilterGroupCondition* createCondition();
    void applyCondition(GridFilterGroupCondition* condition);
    void beginUpdate();
    void endUpdate();
protected:
    virtual void paintEvent(QPaintEvent *);
    virtual void resizeEvent(QResizeEvent *);
private:
    GridViewBase* m_view;
    QColor m_operatorColor;
    FilterEditorGroupWidget* m_groupWidget;
    int m_updateCount;
};

class FilterEditorGroupWidget: public QWidget
{
    Q_OBJECT
public:
    FilterEditorGroupWidget(FilterEditor* editor, QWidget* parent);
    FilterEditorGroupWidget* createGroup();
    FilterEditorValueWidget* createValue();
    void removeValueWidget(FilterEditorValueWidget* widget);
    virtual QSize sizeHint() const;
    void updateLayout();
    void clearAll();
    GridFilterGroupCondition* createCondition();
    void applyCondition(GridFilterGroupCondition* condition);
protected:
    virtual void paintEvent(QPaintEvent *);
    void setGroupOperator(GridFilterCondition::GroupOperator op);
private Q_SLOTS:
    void operatorClicked();
    void addClicked();
private:
    FilterEditor* m_editor;
    GridFilterCondition::GroupOperator m_groupOperator;
    QAbstractButton* m_operatorButton;
    QAbstractButton* m_addButton;
    QList<QWidget *> m_widgets;
    QList<QLine> m_branchLines;
};

class FilterEditorValueWidget : public QWidget
{
    Q_OBJECT
public:
    FilterEditorValueWidget(FilterEditor* editor, FilterEditorGroupWidget* parent);
    virtual QSize sizeHint() const;
    void updateLayout();
    GridFilterValueCondition* createCondition();
    void applyCondition(GridFilterValueCondition* condition, const QVariant& value);
    FilterEditorGroupWidget* parentGroupWidget();

protected:
    virtual void paintEvent(QPaintEvent *);
private Q_SLOTS:
    void columnsChanged(int index);
    void operatorChanged(int index);
    void removeClicked();
private:
    FilterEditor* m_editor;
    QComboBox* m_columns;
    QComboBox* m_operator;
    GridEditorWidgetContainer* m_editorContainer;
    QAbstractButton* m_removeButton;
};

class FilterEditorDialog: public QDialog
{
    Q_OBJECT
public:
    FilterEditorDialog(GridViewBase* view, QWidget *parent);
    virtual ~FilterEditorDialog();
    FilterEditor* filterEditor() const;
    void applyFilter();
private Q_SLOTS:
    void dialogOk();
    void dialogCancel();
    void dialogClicked(QAbstractButton * button);
private:
    QDialogButtonBox* m_buttons;
    FilterEditor* m_filterEditor;
};

class FilterDialog : public QDialog
{
    Q_OBJECT
public:
    FilterDialog(GridViewBase* view, GridFilterGroupCondition* condition, QWidget *parent);
    virtual ~FilterDialog();
    void setEnabledSecondField(bool enabled);
    void setCurrentColumnIndex(int index);
    GridFilterGroupCondition* condition() const;
    GridViewBase* view() { return m_view; };
private Q_SLOTS:
    void dialogOk();
    void dialogCancel();
    void dialogClicked(QAbstractButton * button);
    void clickedOR(bool checked);
    void clickedAND(bool checked);
    void clickedANDNOT(bool checked);
    void column1IndexChanged(int index);
    void column2IndexChanged(int index);
private:
    GridViewBase* m_view;
    GridFilterGroupCondition* m_condition;
    QTabWidget* m_tab;
    QWidget* m_filterWidget;
    QComboBox* m_columns1;
    QComboBox* m_columns2;
    QComboBox* m_operator1;
    QComboBox* m_operator2;
    GridEditorWidgetContainer* m_editorContainer1;
    GridEditorWidgetContainer* m_editorContainer2;
    QHBoxLayout* m_findwhatlayout1;
    QHBoxLayout* m_findwhatlayout2;
    QCheckBox* m_addToFilter;
    QRadioButton* m_or;
    QRadioButton* m_and;
    QRadioButton* m_andnot;
    QDialogButtonBox* m_buttons;
    QFormLayout* m_formLayout;
};

class GridFilterHistoryCloseButtonPrimitive : public GridCloseButtonPrimitive
{
public:
    GridFilterHistoryCloseButtonPrimitive(FilterHistoryPopupPrimitive* parent);
protected:
    virtual void doClick(QMouseEvent* e);
private:
};

class FilterHistoryPopupPrimitive : public QObject, public GridWinShadowedPrimitive
{
    Q_OBJECT
public:
    FilterHistoryPopupPrimitive(GridViewPrimitiveBase* parent, GridFilterHistory* history);
    virtual ~FilterHistoryPopupPrimitive();
    virtual void updateLayout();
    virtual QSize sizeHint();
protected:
    QFont getTitleFont() const;
    int getTopOffset() const;
    int itemIndent() const;
    virtual void paintBackground(QPainter& painter);
private:
    QList<GridPushButtonPrimitive *> m_items;
    GridFilterHistory* m_history;
    GridCloseButtonPrimitive* m_closeButton;
    QSize m_sizeHint;
private Q_SLOTS:
    void itemClicked();
    void fillItems();
};

QTITAN_END_NAMESPACE

#endif //QTN_GRID_FILTER_GRAPHICS_H


