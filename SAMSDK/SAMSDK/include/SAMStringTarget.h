/* -*- mode: c++ -*- */
#ifndef SAMStringTarget_h
#define SAMStringTarget_h


// Begin local includes

#include <SAMTarget.h>


/**
 *  This class is designed for string targets.
 */
class SQTCAPI SAMStringTarget : public SAMTarget
{
    Q_OBJECT
public:
    /// Constructor.
    ///< Initial value.
    SAMStringTarget(const QString& initialValue = "");

    /// Destructor.
    virtual ~SAMStringTarget();

Q_SIGNALS:
    void onValueChanged(const QString& val);

public Q_SLOTS:

    virtual void onCmdValue(const QString& newVal);

public:

    /// Returns the name of the target type ("String").
    virtual QString getTypeName() const;

    /// Sets the target's current value.
    ///< New value.
    void setValue(const QString& newValue);

    /// Returns the target's current value.
    QString getValue() const { return m_value; }

protected:

    // Data members

    QString m_value;                       // 40, 5; 48, 6 ///< Current value.
};


#endif  // #ifdef SAMC_SAMStringTarget_h