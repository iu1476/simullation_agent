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

#ifndef QTN_GRIDCONTROLS_H
#define QTN_GRIDCONTROLS_H

#include "QtnGridDef.h"

#include <QStyleOption>
#include <QCheckBox>
#include <QRadioButton>
#include <QLabel>
#include <QProgressBar>
#include <QSizeGrip>
#include <QScrollArea>
#include <QMenu>
#include <QTextEdit>
#include <QPushButton>
#include <QToolButton>


QTITAN_BEGIN_NAMESPACE

class CustomComboBoxPopup;
class PictureComboBox;
class GridBase;
class Grid;
class RowClickEventArgs;

class QTITAN_EXPORT CustomComboBox : public QWidget
{
    Q_OBJECT
public:
    CustomComboBox(QWidget* parent);
    ~CustomComboBox() override;
    const QIcon& icon() const;
    void setIcon(const QIcon& icon);
    Qt::Alignment iconAlignment() const;
    void setIconAlignment(Qt::Alignment alignment);
    Qt::Alignment alignment() const;
    void setAlignment(Qt::Alignment alignment);
    bool isModified() const;
    void setModified(bool modified);
    virtual void showPopup();
    virtual void hidePopup() = 0;
    int popupButtons() const;
    void setPopupButtons(int buttons);
    QSize sizeHint() const override;
protected:
    virtual QWidget* editorWidget() = 0;
    virtual void undoModified() = 0;
    virtual void createPopup() = 0;
    virtual void saveDefaultState();
    virtual void initStyleOption(QStyleOptionComboBox *option) const;

    QStyle::SubControl newHoverControl(const QPoint &pos);
    bool updateHoverControl(const QPoint &pos);
    void updateArrow(QStyle::StateFlag state);
    bool event(QEvent *event) override;
    void paintEvent(QPaintEvent* e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void keyPressEvent(QKeyEvent *e) override;
    void updatePopupButtons();
Q_SIGNALS:
    void dataChanged();
private:
    QIcon m_icon;
    Qt::Alignment m_iconAlignment;
    Qt::Alignment m_alignment;
    QStyle::StateFlag arrowState;
    QStyle::SubControl hoverControl;
    QRect hoverRect;
protected:
    CustomComboBoxPopup* m_popup;
    int m_popupButtons;
    bool m_modified;
    friend class CustomComboBoxPopup;
};

class QTITAN_EXPORT GridEditorButton : public QAbstractButton
{
public:
    GridEditorButton(QWidget* parent = 0);
    QSize sizeHint() const override;
    bool autoRise() const;
    void setAutoRaise(bool autoRaise);
protected:
    void paintTexture(QPainter& painter, const QColor& accentColor, const QRect& rect);
    QPalette getButtonPalette() const;
    void paintEvent(QPaintEvent *e) override;
private:
    bool m_autoRise;
};

class QTITAN_EXPORT EditorPopup : public QWidget
{
    Q_OBJECT
public:
    enum Buttons {
        None = 0x000,
        OkButton = 0x001,
        CancelButton = 0x002,
        CrossButton = 0x004,
        AllButtons = OkButton | CancelButton | CrossButton
    };
    EditorPopup(QWidget* parent, bool okButton = true, bool cancelButton = true, bool crossButton = true);
    QSize sizeHint() const override;
    void setCentralWidget(QWidget* w);
    QWidget* centralWidget() const;
    void setAutoHiding(bool flag);
    QAbstractButton* okButton() const;
    QAbstractButton* cancelButton() const;
    QAbstractButton* crossButton() const;
protected:
    void paintEvent(QPaintEvent *) override;
    void setVisible(bool visible) override;
    virtual QIcon getButtonIcon(EditorPopup::Buttons button);
    void updateButtons();
private:
    QAbstractButton* m_okButton;
    QAbstractButton* m_cancelButton;
    QAbstractButton* m_closeButton;
    bool m_autoHiding;
    QWidget* m_centralWidget;
    QSizeGrip* m_grip;
public Q_SLOTS:
    virtual void okClick();
    virtual void cancelClick();
    virtual void closeClick();
};

class QTITAN_EXPORT CustomComboBoxPopup : public EditorPopup
{
public:
    CustomComboBoxPopup(CustomComboBox* parent, bool okButton = true, bool cancelButton = true, bool crossButton = true);
protected:
    void hideEvent(QHideEvent *) override;
    void cancelClick() override;
private:
    CustomComboBox* m_comboBox;
};


class QTITAN_EXPORT PictureEditorWidget : public QScrollArea
{
    Q_OBJECT
public:
    PictureEditorWidget(QWidget* parent = Q_NULL);
    void setPixmap(const QPixmap& pixmap);
    QPixmap pixmap() const;
    bool isModified() const;
    void setModified(bool m = true);
protected:
    virtual void create();
    void contextMenuEvent(QContextMenuEvent* event) override;
    void setPixmapInternal(const QPixmap& pixmap, bool modified);
private:
    void createActions();
    void zoomImage(double factor);
    void loadImage(const QString& fileName);
    void saveImage(const QString& fileName, const QString& format);
    QLabel* m_image;
    QAction* m_loadAction;
    QAction* m_saveAction;
    QAction* m_copyAction;
    QAction* m_pasteAction;
    QAction* m_zoomInAction;
    QAction* m_zoomOutAction;
    QAction* m_adjustSizeAction;
    QAction* m_actualSizeAction;
    QAction* m_printAction;
    QMenu* m_contextMenu;
    double m_zoomFactor;
    bool m_modified;
    public Q_SLOTS:
    void load();
    void save();
    void copy();
    void paste();
    void zoomIn();
    void zoomOut();
    void adjustSize();
    void actualSize();
    void print();
Q_SIGNALS:
    void pictureChanged();
};

class QTITAN_EXPORT PictureEditorPopup : public CustomComboBoxPopup
{
public:
    PictureEditorPopup(PictureComboBox* parent);
protected:
};

class QTITAN_EXPORT PictureComboBox : public CustomComboBox
{
    Q_OBJECT
public:
    PictureComboBox(QWidget* parent = Q_NULL);
    void setPixmap(const QPixmap& pm);
    QPixmap pixmap() const;
    void showPopup() override;
    void hidePopup() override;
protected:
    QWidget* editorWidget() override;
    void undoModified() override;
    void saveDefaultState() override;
    void createPopup() override;
private:
    PictureEditorWidget* m_pictureEditor;
    QPixmap m_statepm;
protected Q_SLOTS:
    void pictureChanged();
};

class QTITAN_EXPORT TableComboBox : public CustomComboBox
{
    Q_OBJECT
public:
    TableComboBox(QWidget* parent = Q_NULL);
    void showPopup() override;
    void hidePopup() override;
    Grid* grid() const;
    void setModel(QAbstractItemModel* model);
    void setModelColumn(int modelColumn);
protected:
    QWidget* editorWidget() override;
    void undoModified() override;
    void saveDefaultState() override;
    void createPopup() override;
    void initStyleOption(QStyleOptionComboBox *option) const override;
private:
    Grid* m_grid;
    int m_modelColumn;
    int m_oldRowIndex;
    private Q_SLOTS:
    void grid_focusRowChanged(int oldRowIndex, int rowIndex);
    void grid_rowClicked(RowClickEventArgs* args);
};

class QTITAN_EXPORT TableComboBoxPopup : public CustomComboBoxPopup
{
public:
    TableComboBoxPopup(TableComboBox* parent);
protected:
    void okClick() override;
};

class QTITAN_EXPORT TextComboBox : public CustomComboBox
{
    Q_OBJECT
public:
    friend class TextComboBoxPopup;
    TextComboBox(QWidget* parent = Q_NULL);
    QString text() const;
    void setText(const QString& text);
    bool isHTML() const;
    void setHTML(bool html);
    QTextEdit* textEdit();
    void showPopup() override;
    void hidePopup() override;
protected:
    QWidget* editorWidget() override;
    void undoModified() override;
    void saveDefaultState() override;
    void createPopup() override;
private:
    QTextEdit* m_textEditor;
    bool m_html;
    QString m_statetext;
    private Q_SLOTS:
    void textChanged();
};

class QTITAN_EXPORT TextComboBoxPopup : public CustomComboBoxPopup
{
    Q_OBJECT
public:
    friend class TextComboBox;
    TextComboBoxPopup(TextComboBox* parent);
private:
};

class QTITAN_EXPORT GridCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    enum Appearance {
        StyledAppearance,
        CheckBoxAppearance,
        RadioButtonAppearance
    };
    explicit GridCheckBox(QWidget* parent = Q_NULL);
    ~GridCheckBox() override;
    void setOwner(GridBase* gridBase);
    GridCheckBox::Appearance appearance() const;
    void setAppearance(GridCheckBox::Appearance appearance);
    void setAlignment(Qt::Alignment flag);
    Qt::Alignment alignment() const;
    bool hitAnywhereEnabled() const;
    void setHitAnywhereEnabled(bool enabled);
    bool isMouseOverPaintEnabled() const;
    void setMouseOverPaintEnabled(bool enabled);
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent* e) override;
    void keyPressEvent(QKeyEvent *e) override;
    bool hitButton(const QPoint &pos) const override;
    QRect clickAreaRect(QStyleOptionButton* option) const;
private:
    GridBase* m_owner;
    GridCheckBox::Appearance m_appearance;
    Qt::Alignment m_alignment;
    bool m_hitAnywhereEnabled;
    bool m_mouseOverPaint;
};

class GridRowCheckBox : public GridCheckBox
{
    Q_OBJECT
public:
    GridRowCheckBox(QWidget* parent = Q_NULL) : GridCheckBox(parent) {}
};

class GridRowRadioButton : public QRadioButton
{
    Q_OBJECT
public:
    GridRowRadioButton(QWidget* parent = Q_NULL) : QRadioButton(parent) {}
};

class QTITAN_EXPORT GridProgressBar : public QProgressBar
{
    Q_OBJECT
public:
    enum EditFieldKind
    {
        emNone,
        emSpinBox,
        emDial
    };
    explicit GridProgressBar(QWidget* parent = Q_NULL);
    EditFieldKind editFieldKind() const;
    void setEditFieldKind(EditFieldKind kind);
    void stepBy(int steps);
    void setSingleStep(double val);
    double singleStep() const;
    bool wrapping() const;
    void setWrapping(bool wrapping);
    int bound(int val) const;
protected:
    void paintEvent(QPaintEvent *) override;
    virtual void keyPressEvent(QKeyEvent *event) override;
    virtual void keyReleaseEvent(QKeyEvent *event) override;
    virtual void wheelEvent(QWheelEvent *event) override;
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseReleaseEvent(QMouseEvent *event) override;
    void timerEvent(QTimerEvent *event) override;
    void changeEvent(QEvent *event) override;
protected:
    void spin_initStyleOption(QStyleOptionSpinBox* spinBoxOption);
    void dial_initStyleOption(QStyleOptionSlider* option);
    bool updateSpiBoxHoverControl(const QPoint& pos);
    QStyle::SubControl newSpinBoxHoverControl(const QPoint &pos);
    void spin_reset();
    void spin_updateState(bool up, bool fromKeyboard = false);
    QAbstractSpinBox::StepEnabled spin_stepEnabled() const;
    QVariant bound(const QVariant &val, const QVariant &old, int steps) const;
    int notchSize() const;
    int dial_valueFromPoint(const QPoint &p) const;
protected:
    enum Button {
        None = 0x000,
        Keyboard = 0x001,
        Mouse = 0x002,
        Wheel = 0x004,
        ButtonMask = 0x008,
        Up = 0x010,
        Down = 0x020,
        DirectionMask = 0x040
    };
    EditFieldKind m_editFieldKind;
    int m_buttonState;
    QAbstractSpinBox::ButtonSymbols m_buttonSymbols;
    bool m_accelerate;
    int m_acceleration;
    int m_effectiveSpinRepeatRate;
    int m_spinBoxClickTimerId;
    int m_spinBoxClickThresholdTimerId;
    int m_spinBoxClickTimerInterval;
    int m_spinBoxClickThresholdTimerInterval;
    QStyle::SubControl m_hoverControl;
    QRect m_hoverRect;
    double m_singleStep;
    double m_pageStep;
    bool m_wrapping;
    double m_notchTarget;
};

class QTITAN_EXPORT GridToolButton : public QPushButton
{
    Q_OBJECT
public:
    GridToolButton(QWidget* parent);
    void setHasMenu(bool hasMenu);
protected:
    void initStyleOption(QStyleOptionButton* option) const
#ifdef QTN_QT6
        override
#endif
        ;
    void paintEvent(QPaintEvent* e) override;
private:
    bool m_hasMenu;
};

class QTITAN_EXPORT GridGroupPanelToolButton : public GridToolButton
{
    Q_OBJECT
public:
    GridGroupPanelToolButton(QWidget* parent = Q_NULL);
};

QTITAN_END_NAMESPACE

#endif //QTN_GRIDCONTROLS_H

