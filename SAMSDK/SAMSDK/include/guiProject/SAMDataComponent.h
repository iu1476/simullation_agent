/* -*- mode: c++ -*- */
#ifndef SAMDataComponent_h
#define SAMDataComponent_h

#include <SQTIAPI.h>
#include <QString>

/**
 *  This class is the base class for widgets that accepts input from the user
 *  and supports API's to handle the input.
 */
class SQTIAPI SAMDataComponent
{
public:
    /// Destructor.
    ~SAMDataComponent();

protected:
    /// Constructor.
    SAMDataComponent();

private:
    /// Undefined copy constructor (this class has no copy semantics).
    SAMDataComponent(const SAMDataComponent&);
    /// Undefined assignment operator (this class has no copy semantics).
    SAMDataComponent& operator=(const SAMDataComponent&);

public:

    /// Typedef for callback functions (temporary; to be removed).
    //typedef long (*AFXCallbackProc)( FXObject *, FXSelector, void * );

    /// Clears the widget's value.
    virtual void clearValue();

    /// Returns true if the widget currently has a value.
    virtual bool hasValue() const;

    /// Returns true if the widget's value has been changed by the user since
    /// it was last set programmatically.
    virtual bool isValueChanged() const;

    /// Sets the widget's value-changed flag.
    ///< New value-changed flag value.
    virtual void setValueChangedFlag(bool flag);

    /// 
    //void addValueChangedCallback( AFXCallbackProc, void * );

    ///
    //void removeValueChangedCallback( AFXCallbackProc, void * );

    /// Sets the widget's check state (if supported).  If this widget does not
    /// support the check state, this method does nothing.
    //virtual void setCheckValue( bool );

    /// Returns the widget's check state (if supported).  If this widget does
    /// not support the check state, this method always returns false.
    //virtual bool getCheckValue() const;

    /// Returns true if the widget's check state (if supported) has been
    /// changed by the user since it was last set programmatically.  If this
    /// widget does not support the check state, this method always returns
    /// false.
    //virtual bool isCheckStateChanged() const;

    /// 
    //void addToggleValueChangedCallback( AFXCallbackProc, void * );

    ///
    //void removeToggleValueChangedCallback( AFXCallbackProc, void * );

    /// Turns on or off expression evaluation for the widget.  This method does
    /// nothing if it is called for a widget whose class does not support
    /// expression evaluation.
    void setExpressionEvaluation(bool supportExpEval);

    /// Returns true if this widget supports evaluate expressions.
    bool hasExpressionEvaluation() const;

    /// Returns true if the class of this widget supports expression
    /// evaluation.
    virtual bool hasExpressionSupport() const;

protected:

    /// Sets the options of the widget (if needed) depending on whether it
    /// needs to support expression evaluation.
    virtual void adjustForExpressionEvaluation();

    bool m_valueChanged;        ///< true if the value of this widget has been
                                ///< changed by the user since it was last set
                                ///< by API's such as setValue().
    bool m_evalExpression;      ///< true if this widget would evaluate
                                ///< expressions as long as the widget class
                                ///< supports it.
};


#endif  // #ifdef afxW_SAMDataComponent_h