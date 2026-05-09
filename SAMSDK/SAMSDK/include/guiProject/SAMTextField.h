/* -*- mode: c++ -*- */
#ifndef afxW_SAMTextField_h
#define afxW_SAMTextField_h


// Begin local includes
#include <SQTIAPI.h>
#include <omiComplex.h>
#include <QLineEdit>

class QCheckBox;
class QRadioButton;
class QLabel;


/// Flags for SAM textfield options.
enum 
{
    SAMTEXTFIELD_STRING = 0x00000000,    ///< Value field is a string.
    SAMTEXTFIELD_INTEGER = 0x00020000,    ///< Value field is an integer.
    SAMTEXTFIELD_FLOAT = 0x00040000,    ///< Value field is a double.
    SAMTEXTFIELD_COMPLEX = SAMTEXTFIELD_INTEGER | SAMTEXTFIELD_FLOAT,
    ///< Value fields consist of the real and imaginay components of a complex number.
    SAMTEXTFIELD_CHECKBUTTON = 0x00100000,    ///< Use a check button instead of a label.
    SAMTEXTFIELD_RADIOBUTTON = 0x00200000,    ///< Use a radio button instead of a label.
    SAMTEXTFIELD_VERTICAL = 0x00400000,    ///< Orient label or button above text field.
    SAMTEXTFIELD_READONLY = 0x00800000,    ///< Configure text field to the read-only state.
    SAMTEXTFIELD_IME = 0x01000000     ///< Allow IME (Japanese etc.) input
};


/**
 * This class contains a label that precedes a text field that allows the
 * user to enter in text.
 */
class SQTIAPI SAMTextField : public QWidget
{
    Q_OBJECT

protected:
    QLineEdit* textField;         // 280, 35 Value textfield
    QLineEdit* imTextField;       // 288, 36 Imaginary value field; for complex numbers
    QLabel* label;                  // 296, 37 The label
    QCheckBox* checkButton;         // 304, 38 Check button
    QRadioButton* radioButton;      // 312, 39 Radio button
    int           precision;        // 320, 80 Precision for reals
    //FXExponent      expDisplay;     // Exponent display
    uint          ltfOptions;     // 328, 82 Class specific options
    QLabel* imPlusLabel; // 336, 42
    QLabel* imLabel; // 344, 43

protected:
    SAMTextField();
    virtual void layout();
    virtual bool validRealText(const QString& str) const;
    virtual bool validText() const;
    void applyLayoutHints();

    // Makes the text field shown in the normal state.
    void configureEditable();

    // Makes the text field shown in the read-only state.
    void configureReadOnly();

private:
    SAMTextField(const SAMTextField&);
    SAMTextField& operator=(const SAMTextField&);

public slots:
    /// Message ID's.

    void onCmdCheckBox(int);
    void onCmdRadioButton();
    void onCmdTextEdit(const QString&);
    void onCmdImgTextEdit(const QString&);
    /*
    int onCmdGetIntValue(void*);
    int onCmdGetRealValue(void*);
    int onCmdGetStringValue(QObject*, uint, void*);
    int onCmdGetImaginaryValue(void*);

    int onCmdSetIntValue(void*);
    int onCmdSetRealValue(void*);
    int onCmdSetStringValue(void*);
    int onCmdSetImaginaryValue(void*);

    int onChanged(void*);
    int onTextChanged(void*);
    int onImgTextChanged(void*);

    int onUpdate(void*);

    int onLeftBtnPress(void*);
    int onKeyPress(void*);*/

public:

    /// Constructor.
    SAMTextField(QWidget* p,                        ///< Parent widget.
        int ncols,                                  ///< Number of columns.
        const QString& labelText,                   ///< Label string.
        QObject* tgt = nullptr,                     ///< Message target.
        int sel = 0,                                ///< Message ID.
        uint opts = SAMTEXTFIELD_STRING             ///< Options and hints.
    );

    /// Destructor.
    virtual ~SAMTextField();
    /*
    /// Creates the text field.
    virtual void create();

    /// Disables the text field.
    virtual void disable();

    /// Enables the text field.
    virtual void enable();

    /// Returns the default width of the text field.
    int getDefaultWidth();

    /// Sets the label's text font.
    ///< Label font.
    void setLabelFont(const QFont& fnt);

    /// Returns the label's font.
    const QFont& getLabelFont() const;

    /// Returns true if the text in the input field may be edited.
    bool isEditable() const;

    /// Sets the editable state for the text field.
    ///< If true, text can be edited.
    void setEditable(bool edit = true);

    /// Returns true if the text field appears in the read-only state.
    bool isReadOnlyState() const;

    /// Sets the read-only state of the text field.
     ///< Read-only state.
    void setReadOnlyState(bool readonly = true);

    /// Returns true if the layout orientation is vertical.
    bool isVerticalLayout() const;

    /// Sets the layout orientation of the text field.
    ///< Vertical flag.
    void setVerticalLayout(bool vertical);

    /// Moves the focus to the text field.
    virtual void setFocus();

    /// Moves the focus to the input field of the widget.
    virtual void setFocusToTextField() const;

    /// Moves the focus to the input field for the imaginary part.
    virtual void setFocusToImaginaryTextField() const;

    /// Moves the focus to the check button or the radio button (if existed) of
    /// the widget.
    virtual void setFocusToCheckButton() const;

    /// Sets the cursor position.
    void setCursorPos(int pos ///< Position.
    );

    /// Returns the cursor position.
    int getCursorPos() const { return textField->cursorPosition(); }

    /// Sets the label text.
    void setLabelText(const QString& txt ///< Label text.
    );

    /// Returns the label text.
    QString getLabelText() const;

    /// Returns the offset in pixels from the left edge of the check/radio
    /// button to the left edge of the label text; returns 0 if the widget
    /// does not have a check/radio button.
    int getLabelOffset() const;

    /// Sets the text in the input field.
    ///< Text field text.
    void setText(const QString& text);

    /// Returns the text.
    QString getText() const { return textField->text(); }

    /// Sets the imaginary text for the complex text field.
    ///< Imaginary text field text.
    void setImaginaryText(const QString& text);

    /// Returns the imaginary text for the complex text field.
    QString getImaginaryText() const { return imTextField->text(); }

    /// Sets the number of columns.
    /// Note: The column width is based on the width of "m" of the font used.
    ///< Number of columns.
    void setNumColumns(int cols);

    /// Returns the number of columns.
    int getNumColumns() const { return textField->width(); }

    /// Sets the text justification mode.
    ///< Justification flag.
    void setJustify(uint mode);

    /// Returns the text justification mode.
    uint getJustify() const;

    /// Select the specified number of characters starting at given position.
    bool setSelection(
        int pos, ///< Position.
        int len  ///< Length.
    );

    /// Sets the precision of the text field for real and complex types.
    /// Limitation: If an SAMTextField widget uses an SAMFloatKeyword object as
    /// its target, the widget must have SAMTEXTFIELD_FLOAT as one of its
    /// options for the precision setting to take effect.
    void setPrecision(int p ///< Precision.
    ) {
        precision = p;
    }

    /// Returns the precision of the text field for real and complex types.
    int getPrecision() { return precision; }

    /// Sets the message target of the check button or the radio button.
    void setCheckButtonTarget(
        QObject*,             ///< Target.
        bool checkVal = false  ///< Check state.
    );

    // Returns the message target of the check button or the radio button.
    QObject* getCheckButtonTarget() const { return checkButtonTarget; }

    /// Sets the message ID of the check button or the radio button.
    void setCheckButtonSelector(int sel ///< Selector.
    );

    // Returns the message ID of the check button or the radio button.
    int getCheckButtonSelector() const { return checkButtonSelector; }

    /// Sets the state of the check button or the radio button.
    void setCheck(bool state ///< Check state.
    );

    /// Returns the state of the check button or the radio button.
    bool getCheck() const;

    /// Returns true if the state of the check button or the radio button has
    /// changed by the user since it was programmatically set last time.
    bool isCheckStateChanged() const;

    /// Sets the focus to the input field and selects its contents.
    void setFocusAndSelection() const;

    /// Sets the focus to the input field for the imaginary part and selects
    /// its contents.
    void setImaginaryFocusAndSelection() const;

    /// Sets the value type (SAMTEXTFIELD_FLOAT, etc.) of the text field.
    void setValueType(uint type ///< Value type.
    );

    /// Returns the value type (SAMTEXTFIELD_FLOAT, etc.) of the text field.
    uint getValueType() const;

    /// Returns the text field style.
    uint getTextStyle() const;

    QWidget* i_getTextField() const { return textField; }

    // Methods inherited from SAMDataComponent:

    /// Clears the widget's value.
    virtual void clearValue();

    /// Returns true if the widget currently has a value.
    virtual bool hasValue() const;

    /// Sets the widget's string value.  This method is valid only if the
    /// widget has the SAMTEXTFIELD_STRING option set.
    void setValue(const QString& value ///< Value.
    );

    /// Sets the widget's integer value.  This method is valid only if the
    /// widget has the SAMTEXTFIELD_INTEGER option set.
    void setValue(int value ///< Value.
    );

    /// Sets the widget's floating-point value.  This method is valid only if
    /// the widget has the SAMTEXTFIELD_FLOAT option set.
    void setValue(double value ///< Value.
    );

    /// Sets the widget's complex value.  This method is valid only if the
    /// widget has the SAMTEXTFIELD_COMPLEX option set.
    /// ///< Value.
    void setValue(const omiComplex& value);

    /// Returns the widget's integer value.  This method is valid only if the
    /// widget has the SAMTEXTFIELD_INTEGER option set.
    int getIntValue() const;

    /// Returns the widget's floating-point value.  This method is valid only
    /// if the widget has the SAMTEXTFIELD_FLOAT option set.
    double getFloatValue() const;

    /// Returns the widget's complex value.  This method is valid only if the
    /// widget has the SAMTEXTFIELD_COMPLEX option set.
    omiComplex getComplexValue() const;

    /// Returns true if the class of this widget supports expression
    /// evaluation.
    virtual bool hasExpressionSupport() const;

protected:

    /// Displays the imaginary text field for complex types.
    void showImaginaryField();

    /// Hides the imaginary text field for complex types.
    void hideImaginaryField();

    // Methods inherited from SAMDataComponent:

    /// Sets the options of the widget (if needed) depending on whether it
    /// needs to support expression evaluation.
    virtual void adjustForExpressionEvaluation();

private:

    /// Save the target of the check/radio button.
    QObject* checkButtonTarget;

    /// Save the selector of the check/radio button.
    int checkButtonSelector;

    bool setCheckState;   // Previous check state set by setCheck().

    */
};

#endif