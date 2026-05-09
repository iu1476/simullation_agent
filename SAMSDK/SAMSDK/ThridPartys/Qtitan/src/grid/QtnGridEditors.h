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

#ifndef QTN_GRID_EDITORS_H
#define QTN_GRID_EDITORS_H

#include <QHash>
#include <QTextEdit>
#include <QTextDocument>
#include <QComboBox>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QDateTimeEdit>
#include <QLabel>
#include <QSizeGrip>
#include <QScrollArea>
#include <QPushButton>
#include <QToolButton>
#include <QProgressBar>
#include <QEnterEvent>

#include "QtnGridModelController.h"
#include "QtnGridControls.h"
#include "QtnColorButton.h"

QTITAN_BEGIN_NAMESPACE

class GridEditor;
class GridEditorRepository;
class GridViewBase;
class TextComboBox;
class TableComboBox;
class PictureComboBox;
class PictureEditorWidget;
class GridCheckBox;
class GridProgressBar;


class QTITAN_EXPORT GridEditorStyleOption: 
#if (QT_VERSION >= QT_VERSION_CHECK(5, 0, 0))
    public QStyleOptionViewItem
#else
    public QStyleOptionViewItemV4
#endif
{
public:
    explicit GridEditorStyleOption();
public:
    QSize iconSize;
    QString selectedText;
    Qt::CaseSensitivity selectCaseSensitivity;
};

class QTITAN_EXPORT GridEditorSite
{
public:
    virtual ~GridEditorSite();
    virtual void invalidate(bool fullyViewUpdate = false) = 0;
    virtual GridModelDataBinding* dataBinding() const = 0;
    virtual QModelIndex modelIndex() const = 0;
    virtual QWidget* parent() const = 0;
    virtual QRect geometry() const = 0;
    virtual bool isEnabled() const = 0;
    virtual bool isSelected() const = 0;
    virtual void initOption(GridEditorStyleOption* option) = 0;
    virtual void showHint(const QString& text) const = 0;
    virtual void updateCursor(const QCursor& cursor) = 0;
    virtual void linkActivated(const QString& anchor) = 0;
};

class QTITAN_EXPORT GridEditor: public QObject
{
public:
    enum Type
    {
        Auto,
        String,
        Memo,
        ComboBoxBlob,
        Numeric,
        CheckBox,
        Color,
        ComboBox,
        Table,
        DateTime,
        Time,
        Date,
        Picture,
        ComboBoxPicture,
        DelegateAdapter,
        ProgressBar,
        Custom
    };

    enum ActivationPolicyFlag
    {
        NotActivate = 0x0000,
        ActivateByClickNoFocused = 0x0001,
        ActivateByClickFocused = 0x0002,
        ActivateByClick = ActivateByClickNoFocused | ActivateByClickFocused,
        ActivateByMousePressNoFocused = 0x0004,
        ActivateByMousePressFocused = 0x0008,
        ActivateByMousePress = ActivateByMousePressNoFocused | ActivateByMousePressFocused,
        ActivateByDblClickNoFocused = 0x0010,
        ActivateByDblClickFocused = 0x0020,
        ActivateByDblClick = ActivateByDblClickNoFocused | ActivateByDblClickFocused,
        ActivateByKeyboardFocus = 0x0040,
        ActivateByKeyPress = 0x0080,
        ActivateByEnter = 0x0100,
        ActivateByKeyPress_F2 = 0x0200,
        ActivateByEditPress = ActivateByEnter | ActivateByKeyPress_F2,
        EatingKeyEvents = 0x0400, //Accessory flag, do not use it directly
        EatingMouseEvents = 0x0800, //Accessory flag, do not use it directly
        SelectCurrentEvent = 0x1000, //Accessory flag, do not use it directly
        OtherMouseEvents = 0x2000, //Accessory flag, do not use it directly
        ActivateByKeyPress_WithEating = ActivateByKeyPress | EatingKeyEvents,
        ActivateByAnyEvents = ActivateByClick | ActivateByDblClick |
        ActivateByMousePress | ActivateByKeyPress | ActivateByEditPress | ActivateByKeyboardFocus
    };

    Q_DECLARE_FLAGS(ActivationPolicy, ActivationPolicyFlag)

    virtual void initEditor(GridEditorRepository* repository, GridEditorSite* site) = 0;
    virtual GridEditorRepository* editorRepository() const = 0;
    virtual GridEditorSite* site() const = 0;
    virtual bool isEditMode() = 0;
    virtual void setEditMode(bool mode) = 0;
    virtual QVariant getContextValue() const = 0;
    virtual QString getToolTipText() const = 0;
    virtual void updateContext(const QVariant& value) = 0;
    virtual bool isContextModified() = 0;
    virtual bool isValidated() = 0;
    virtual QWidget* getCellWidget() = 0;
    virtual void repositoryUpdated() = 0;
    virtual bool validate() = 0;
    //editor's events
    virtual void paintEvent(QPainter& painter, const GridEditorStyleOption& option) = 0;
    virtual void mouseMoveEvent(QMouseEvent* e) = 0;
    virtual void mousePressEvent(QMouseEvent* e) = 0;
    virtual void mouseReleaseEvent(QMouseEvent* e) = 0;
    virtual void mouseClickEvent(QMouseEvent* e) = 0;
    virtual void mouseDblClickEvent(QMouseEvent* e) = 0;
    virtual void mouseOverEvent(QEnterEvent* e) = 0;
    virtual void mouseOutEvent() = 0;
    virtual void wheelEvent(QWheelEvent* e) = 0;
    virtual void focusInEvent(QFocusEvent* e) = 0;
    virtual void focusOutEvent(QFocusEvent* e) = 0;
    virtual void keyPressEvent(QKeyEvent* e) = 0;
};

class QTITAN_EXPORT GridEditorBase: public GridEditor
{
public:
    explicit GridEditorBase();
    ~GridEditorBase() override;
    void initEditor(GridEditorRepository* repository, GridEditorSite* site) override;
    GridEditorRepository* editorRepository() const override;
    GridEditorSite* site() const override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;
    void mouseClickEvent(QMouseEvent* e) override;
    void mouseDblClickEvent(QMouseEvent* e) override;
    void mouseOverEvent(QEnterEvent* e) override;
    void mouseOutEvent() override;
    void wheelEvent(QWheelEvent* e) override;
    void focusInEvent(QFocusEvent *) override;
    void focusOutEvent(QFocusEvent *) override;
    void keyPressEvent(QKeyEvent* e) override;
    void updateContext(const QVariant& value) override;
    void repositoryUpdated() override;
    bool isEditMode() override;
    void setEditMode(bool mode) override;
    bool isContextModified() override;
    QVariant getContextValue() const override;
    QString getToolTipText() const override;
    bool isValidated() override;
    QWidget* getCellWidget() override;
    bool validate() override;
public:
    virtual void createEditModeContext() = 0;
    virtual void destroyEditModeContext() = 0;
    virtual void setValueToWidget(const QVariant& value) = 0;
public:
    void beginUpdateContext();
    void endUpdateContext();
    void setEditingValue(const QVariant& value);
    const QVariant& getEditingValue() const;
    bool isContextUpdating() const;
protected:
    void setContextModified(bool modified);
    void paintSimpleText(QPainter& painter, const GridEditorStyleOption& option, const QString& text);
    void editingValueUpdated(const QVariant& value, bool updateSite = true);
protected:
    GridEditorRepository* m_editorRepository;
    bool m_editMode;
    bool m_needToolTip;
    QVariant m_contextValue;
    QVariant m_contextEditingValue;
private:
    GridEditorSite* m_site;
    bool m_contextValidated;
    bool m_contextModified;
    int m_updateContextCount;
};

class QTITAN_EXPORT GridEditorRepository: public QObject
{
    Q_OBJECT
public:
    friend class GridEditorBase;
    explicit GridEditorRepository();
    virtual ~GridEditorRepository();
    virtual GridEditor* createEditor() = 0;
    virtual int widthForHeight(int height, const QVariant& value);
    virtual int heightForWidth(int width, const QVariant& value);
    QString valueToText(const QVariant& value);
    void setAlignment(Qt::Alignment alignment);
    Qt::Alignment alignment() const;
    const QIcon& icon() const;
    void setIcon(const QIcon& icon);
    Qt::Alignment iconAlignment() const;
    void setIconAlignment(Qt::Alignment alignment);
    bool isEnabled() const;
    void setEnabled(bool enabled);
    bool isEditable() const;
    void setEditable(bool editable);
    bool transparentBackground() const;
    void setTransparentBackground(bool transparent);
    GridEditor::ActivationPolicy editorActivationPolicy() const;
    void setEditorActivationPolicy(GridEditor::ActivationPolicy activationPolicy);
    bool autoSelect() const;
    void setAutoSelect(bool autoSelect);
    bool isHintVisible() const;
    void setHintVisible(bool visible);
    QVariant defaultValue(Qt::ItemDataRole role) const;
    void setDefaultValue(const QVariant& value, Qt::ItemDataRole role);
    void removeDefaultValue(Qt::ItemDataRole role);
    bool validateOnEnter() const;
    void setValidateOnEnter(bool flag);
    bool isValidationEnabled() const;
    void setValidationEnabled(bool b);
    QValidator* validator() const;
    void setValidator(QValidator* validator);
    const QLocale& locale() const;
    void setLocale(const QLocale& locale);
    bool immediatePost() const;
    void setImmediatePost(bool b);
public:
    virtual void initialize(GridViewBase* view, GridModelDataBinding* binding);
    GridViewBase* view() const;
    GridModelDataBinding* dataBinding() const;
    void changed();
protected:
    virtual QString convertToText(const QVariant& value);
    QVariant m_defValueDisplay;
    QVariant m_defValueEdit;
private:
    GridViewBase* m_view;
    GridModelDataBinding* m_dataBinding;
    QList<GridEditor *> m_editors;
    Qt::Alignment m_alignment;
    QIcon m_icon;
    Qt::Alignment m_iconAlignment;
    bool m_enabled;
    bool m_editable;
    bool m_transparentBackground;
    GridEditor::ActivationPolicy m_editorActivationPolicy;
    bool m_autoSelect;
    bool m_hintVisible;
    bool m_validateOnEnter;
    bool m_validationEnabled;
    QValidator* m_validator;
    QLocale m_locale;
    bool m_immediatePost;
};

class QTITAN_EXPORT GridStringEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    explicit GridStringEditorRepository();
    GridEditor* createEditor() override;
public:
    const QString& inputMask() const;
    void setInputMask(const QString& mask);
    QLineEdit::EchoMode echoMode() const;
    void setEchoMode(QLineEdit::EchoMode mode);
    int maxLength() const;
    void setMaxLength(int length);
    bool isHLink() const;
    void setHLink(bool link);
private:
    QString m_inputMask;
    QLineEdit::EchoMode m_echoMode;
    int m_maxLength;
    bool m_hlink;
};

class QTITAN_EXPORT GridStringEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridStringEditor();
    ~GridStringEditor() override;
    QWidget* getCellWidget() override;
    void repositoryUpdated() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void mouseOverEvent(QEnterEvent* e) override;
    void mouseOutEvent() override;
    void focusInEvent(QFocusEvent* e) override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
private:
    QLineEdit* m_textEdit;
private Q_SLOTS:
    void textEdited(const QString &text);
};

class QTITAN_EXPORT GridNumericEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    explicit GridNumericEditorRepository();
    GridEditor* createEditor() override;
public:
    double maximum() const;
    void setMaximum(double max);
    double minimum() const;
    void setMinimum(double min);
    void getRange(double& minimum, double& maximum) const;
    void setRange(double minimum, double maximum);
    const QString& prefix() const;
    void setPrefix(const QString& prefix);
    const QString& suffix() const;
    void setSuffix(const QString& suffix);
    int decimals() const;
    void setDecimals(int prec);
    void setSingleStep(double val);
    double singleStep() const;
    bool wrapping() const;
    void setWrapping(bool wrapping);
protected:
    QString convertToText(const QVariant& value) override;
private:
    double m_maximum;
    double m_minimum;
    QString m_prefix;
    QString m_suffix;
    int m_decimals;
    double m_singleStep;
    bool m_wrapping;
};

class QTITAN_EXPORT GridNumericEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridNumericEditor();
    ~GridNumericEditor() override;
    QWidget* getCellWidget() override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void focusInEvent(QFocusEvent* e) override;
private:
    QDoubleSpinBox* m_numericEdit;
private Q_SLOTS:
    void valueChanged(double value);
};

class QTITAN_EXPORT GridProgressEditorRepository: public GridNumericEditorRepository
{
    Q_OBJECT
public:
    explicit GridProgressEditorRepository();
    GridEditor* createEditor() override;
public:
    void setTextVisible(bool textVisible);
    bool isTextVisible() const;
    bool isDialEdit() const;
    void setDialEdit(bool dial);
protected:
    QString convertToText(const QVariant& value) override;
private:
    bool m_textVisible;
    bool m_dialEdit;
};


class QTITAN_EXPORT GridProgressEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridProgressEditor();
    ~GridProgressEditor() override;
    QWidget* getCellWidget() override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void setEditMode(bool mode) override;
private:
    GridProgressBar* m_progressEdit;
private Q_SLOTS:
    void valueChanged(int value);
};

class QTITAN_EXPORT GridCheckBoxEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    explicit GridCheckBoxEditorRepository();
    GridEditor* createEditor() override;
    void setTristate(bool state = true);
    bool isTristate() const;
    GridCheckBox::Appearance appearance() const;
    void setAppearance(GridCheckBox::Appearance appearance);
protected:
    QString convertToText(const QVariant& value) override;
private:
    bool m_tristate;
    GridCheckBox::Appearance m_appearance;
    friend class GridCheckBoxEditor;
};

class QTITAN_EXPORT GridCheckBoxEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridCheckBoxEditor();
    ~GridCheckBoxEditor() override;
    QWidget* getCellWidget() override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void setEditMode(bool mode) override;
private:
    GridCheckBox* m_checkEdit;
private Q_SLOTS:
    void stateChanged(int state);
};

class GridColorEditorRepository : public GridEditorRepository
{
public:
    GridColorEditorRepository();
    GridEditor* createEditor() override;
protected:
    QString convertToText(const QVariant& value) override;
private:
};

class GridColorEditor : public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridColorEditor();
    ~GridColorEditor() override;
    QWidget* getCellWidget() override;
    void repositoryUpdated() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void mouseOverEvent(QEnterEvent* e) override;
    void mouseOutEvent() override;
    void focusInEvent(QFocusEvent* e) override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void setEditMode(bool mode) override;
private:
    ColorPickerButton* m_button;
private Q_SLOTS:
    void colorChanged(const QColor& color);
};

class QTITAN_EXPORT GridComboBoxEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    explicit GridComboBoxEditorRepository();
    GridEditor* createEditor() override;
    bool isComboBoxEditable() const;
    void setComboBoxEditable(bool editable);
public:
    void initialize(GridViewBase* view, GridModelDataBinding* binding) override;
private:
    bool m_comboBoxEditable;
    friend class GridComboBoxEditor;
};

class QTITAN_EXPORT GridComboBoxEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridComboBoxEditor();
    ~GridComboBoxEditor() override;
    QWidget* getCellWidget() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
private:        
    void resolveValue(int index, QVariant& value);
    QComboBox* m_comboBox;
private Q_SLOTS:
    void currentIndexChanged(int index);
};


class QTITAN_EXPORT GridDateTimeEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    explicit GridDateTimeEditorRepository();
    GridEditor* createEditor() override;
    bool calendarPopup() const;
    void setCalendarPopup(bool flag);
    QDateTime maximumDateTime() const;
    void setMaximumDateTime(const QDateTime& dt);
    QDate maximumDate() const;
    void setMaximumDate(const QDate& max);
    QTime maximumTime() const;
    void setMaximumTime(const QTime& max);
    QDate minimumDate() const;
    void setMinimumDate(const QDate& min);
    QDateTime minimumDateTime() const;
    void setMinimumDateTime(const QDateTime& dt);
    QTime minimumTime() const;
    void setMinimumTime(const QTime& min);
    Qt::TimeSpec timeSpec() const;
    void setTimeSpec(Qt::TimeSpec spec);
    const QString& displayFormat() const;
    void setDisplayFormat(const QString& format);
    void getDateRange(QDate &min, QDate& max) const;
    void setDateRange(const QDate& min, const QDate& max);
    void getDateTimeRange(QDateTime& min, QDateTime& max) const;
    void setDateTimeRange(const QDateTime& min, const QDateTime& max);
    void getTimeRange(QTime& min, QTime& max) const;
    void setTimeRange(const QTime& min, const QTime& max);
protected:
    QString convertToText(const QVariant& value) override;
private:
    bool m_calendarPopup;
    QDateTime m_maximumDateTime;
    QDate m_maximumDate;
    QTime m_maximumTime;
    QDate m_minimumDate;
    QDateTime m_minimumDateTime;
    QTime m_minimumTime;
    Qt::TimeSpec m_timeSpec;
    QString m_displayFormat;
};

class QTITAN_EXPORT GridDateTimeEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridDateTimeEditor();
    ~GridDateTimeEditor() override;
    QWidget* getCellWidget() override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void focusInEvent(QFocusEvent* e) override;
protected:
    virtual QDateTimeEdit* createDateTimeWidget();
private:
    QDateTimeEdit* m_dtEdit;
private Q_SLOTS:
    virtual void dateTimeChanged(const QDateTime& datetime);
};

class QTITAN_EXPORT GridTimeEditorRepository: public GridDateTimeEditorRepository
{
    Q_OBJECT
public:
    explicit GridTimeEditorRepository();
    GridEditor* createEditor() override;
protected:
    QString convertToText(const QVariant& value) override;
private:
};

class QTITAN_EXPORT GridTimeEditor: public GridDateTimeEditor
{
public:
    explicit GridTimeEditor();
protected:
    QDateTimeEdit* createDateTimeWidget() override;
    void dateTimeChanged(const QDateTime& datetime) override;
private:
};

class QTITAN_EXPORT GridDateEditorRepository: public GridDateTimeEditorRepository
{
    Q_OBJECT
public:
    explicit GridDateEditorRepository();
    GridEditor* createEditor() override;
protected:
    QString convertToText(const QVariant& value) override;
private:
};

class QTITAN_EXPORT GridDateEditor: public GridDateTimeEditor
{
public:
    explicit GridDateEditor();
protected:
    QDateTimeEdit* createDateTimeWidget() override;
    void dateTimeChanged(const QDateTime& datetime) override;
private:
};

class QTITAN_EXPORT GridPictureEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    friend class GridPictureEditor;
    explicit GridPictureEditorRepository();
    GridEditor* createEditor() override;
    int widthForHeight(int height, const QVariant& v) override;
    int heightForWidth(int width, const QVariant& v) override;

    Qt::TransformationMode transformMode() const;
    void setTransformMode(Qt::TransformationMode mode);
    Qt::AspectRatioMode aspectRatioMode() const;
    void setAspectRatioMode(Qt::AspectRatioMode mode);
    bool isScaled() const;
    void setScaled(bool scaled);
    const QString& imageEmptyText() const;
    void setImageEmptyText(const QString& text);
    static QVariant convertToVariant(int typeId, const QPixmap& pixmap);
protected:
    QString convertToText(const QVariant& value) override;
private:
    Qt::TransformationMode m_transformMode;
    Qt::AspectRatioMode m_aspectRatioMode;
    bool m_scaled;
    QString m_imageEmptyText;
private Q_SLOTS:
    void hidePictureEditor();
};

class QTITAN_EXPORT GridPictureEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridPictureEditor();
    ~GridPictureEditor() override;
    QWidget* getCellWidget() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void repositoryUpdated() override;

    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
private:
    PictureEditorWidget* m_inplaceWidget;
    QPixmap m_displayPixmap;
private Q_SLOTS:
    void pictureChanged();
};


class QTITAN_EXPORT GridPictureComboBoxEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    friend class GridPictureComboBoxEditor;
    explicit GridPictureComboBoxEditorRepository();
    GridEditor* createEditor() override;
    Qt::TransformationMode transformMode() const;
    void setTransformMode(Qt::TransformationMode mode);
    Qt::AspectRatioMode aspectRatioMode() const;
    void setAspectRatioMode(Qt::AspectRatioMode mode);
private:
    Qt::TransformationMode m_transformMode;
    Qt::AspectRatioMode m_aspectRatioMode;
private Q_SLOTS:
    void hidePictureEditor();
};

class QTITAN_EXPORT GridPictureComboBoxEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridPictureComboBoxEditor();
    ~GridPictureComboBoxEditor() override;
    QWidget* getCellWidget() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void repositoryUpdated() override;

    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
private:
    PictureComboBox* m_pictureComboBox;
private Q_SLOTS:
    void pictureChanged();
};


class QTITAN_EXPORT GridMemoEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    friend class GridMemoEditor;
    explicit GridMemoEditorRepository();
    GridEditor* createEditor() override;
    int widthForHeight(int height, const QVariant& v) override;
    int heightForWidth(int width, const QVariant& v) override;
    void setCurrentCharFormat(const QTextCharFormat &format);
    QTextCharFormat currentCharFormat() const;
    QTextEdit::AutoFormatting autoFormatting() const;
    void setAutoFormatting(QTextEdit::AutoFormatting features);
    bool tabChangesFocus() const;
    void setTabChangesFocus(bool b);
    void setDocumentTitle(const QString &title);
    const QString& documentTitle() const;
    bool isUndoRedoEnabled() const;
    void setUndoRedoEnabled(bool enable);
    QTextEdit::LineWrapMode lineWrapMode() const;
    void setLineWrapMode(QTextEdit::LineWrapMode mode);
    int lineWrapColumnOrWidth() const;
    void setLineWrapColumnOrWidth(int w);
    QTextOption::WrapMode wordWrapMode() const;
    void setWordWrapMode(QTextOption::WrapMode wrapMode);
    bool overwriteMode() const;
    void setOverwriteMode(bool overwrite);
    int tabStopWidth() const;
    void setTabStopWidth(int width);
    int cursorWidth() const;
    void setCursorWidth(int width);
    bool acceptRichText() const;
    void setAcceptRichText(bool accept);
    bool isHTML() const;
    void setHTML(bool html);
protected:
    void setProperties(QTextEdit* edit) const;
    void setProperties(QTextDocument* document) const;
    QString convertToText(const QVariant& value) override;
private:
    QTextCharFormat m_currentCharFormat;
    QTextEdit::AutoFormatting m_autoFormatting;
    bool m_tabChangesFocus;
    QString m_documentTitle;
    bool m_isUndoRedoEnabled;
    QTextEdit::LineWrapMode m_lineWrapMode;
    int m_lineWrapColumnOrWidth;
    QTextOption::WrapMode m_wordWrapMode;
    bool m_overwriteMode;
    int m_tabStopWidth;
    int m_cursorWidth;
    bool m_acceptRichText;
    bool m_html;
};

class QTITAN_EXPORT GridMemoEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridMemoEditor();
    ~GridMemoEditor() override;
    QWidget* getCellWidget() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void repositoryUpdated() override;

    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void mouseClickEvent(QMouseEvent* e) override;
    void focusInEvent(QFocusEvent* e) override;
private:
    QPoint translateMouseToTextDocument(const QPoint& pos);
    QTextEdit* m_inplaceWidget;
    QTextDocument* m_documentObject;
    QRect m_documentRect;
private Q_SLOTS:
    void textChanged();
};


class QTITAN_EXPORT GridBlobEditorRepository: public GridMemoEditorRepository
{
    Q_OBJECT
public:
    friend class GridBlobEditor;
    GridBlobEditorRepository();
    virtual GridEditor* createEditor();
private:
};

class QTITAN_EXPORT GridBlobEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridBlobEditor();
    ~GridBlobEditor() override;
    QWidget* getCellWidget() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void focusInEvent(QFocusEvent* e) override;
private:
    TextComboBox* m_textComboBox;
private Q_SLOTS:
    void textChanged();
};

class GridDelegateAdapterEditor;
class QTITAN_EXPORT GridDelegateAdapterEditorRepository: public GridEditorRepository
{
    Q_OBJECT
public:
    friend class GridDelegateAdapterEditor;
    explicit GridDelegateAdapterEditorRepository();
    GridEditor* createEditor() override;
public:
    void setDelegate(QAbstractItemDelegate* itemDelegate);
    QAbstractItemDelegate* getDelegate() const;
private:
    QAbstractItemDelegate* m_delegate;
    QHash<QWidget *, GridDelegateAdapterEditor *> m_delegateEditorHash;
private Q_SLOTS:
    void delegateCloseEditor(QWidget* editor, QAbstractItemDelegate::EndEditHint hint = QAbstractItemDelegate::NoHint);
    void delegateCommitData(QWidget* editor);
    void delegateSizeHintChanged(const QModelIndex& index);
};

class QTITAN_EXPORT GridDelegateAdapterEditor: public GridEditorBase
{
    Q_OBJECT
public:
    friend class GridDelegateAdapterEditorRepository;
    explicit GridDelegateAdapterEditor();
    ~GridDelegateAdapterEditor() override;
    QWidget* getCellWidget() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;
    void mouseClickEvent(QMouseEvent* e) override;
    void mouseDblClickEvent(QMouseEvent* e) override;
    void mouseOverEvent(QEnterEvent* e) override;
    void mouseOutEvent() override;
    void wheelEvent(QWheelEvent* e) override;
    void focusInEvent(QFocusEvent*) override;
    void focusOutEvent(QFocusEvent*) override;
    void keyPressEvent(QKeyEvent* e) override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
    void setEditMode(bool mode) override;
protected:
    QAbstractItemModel* model() const;
    QModelIndex modelIndex() const;
    void sendEventToDelegate(QEvent* e);
    void initStyleOption(GridEditorStyleOption* option, const QModelIndex& index) const;
private:
    QWidget* m_widget;
    QVariant m_oldEditValue;
    QAbstractItemModel* m_delegateModel;
};

class QTITAN_EXPORT GridTableEditorRepository: public GridEditorRepository
{
    friend class GridTableEditor;
public:
    explicit GridTableEditorRepository();
    GridEditor* createEditor() override;
private:
};

class QTITAN_EXPORT GridTableEditor: public GridEditorBase
{
    Q_OBJECT
public:
    explicit GridTableEditor();
    ~GridTableEditor() override;
    QWidget* getCellWidget() override;
    void paintEvent(QPainter& painter, const GridEditorStyleOption& option) override;
    void repositoryUpdated() override;
    void updateContext(const QVariant& value) override;
    void createEditModeContext() override;
    void destroyEditModeContext() override;
    void setValueToWidget(const QVariant& value) override;
private:
    void resolveValue(int modelRowIndex, QVariant& value);
    TableComboBox* m_tableComboBox;
    QVariant m_masterModeValue;
private Q_SLOTS:
    void focusChanged();
};

class EditorAutoUpdater
{
public:
    EditorAutoUpdater(GridEditorBase* base)
        : m_base(base)
    {
        m_base->beginUpdateContext();
    }

    ~EditorAutoUpdater()
    {
        m_base->endUpdateContext();
    }
private:
    GridEditorBase* m_base;
};


QTITAN_END_NAMESPACE

#endif //QTN_GRID_EDITORS_H


