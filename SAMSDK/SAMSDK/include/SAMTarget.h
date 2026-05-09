/* -*- mode: c++ -*- */
#ifndef SAMTarget_h
#define SAMTarget_h


// Begin local includes
#include <SQTCAPI.h>
#include <QObject>
#include <QString>

/**
 *  This class is the base class for all target objects.
 */
class SQTCAPI SAMTarget : public QObject
{
    Q_OBJECT

public:

    /// Destructor.
    ~SAMTarget();

protected:

    /// Constructor.
    SAMTarget();

public:

    /// Flags for the type of target.
    // Note: This enum should be moved to protected once getType() is removed
    //       from this class.
    enum Type
    {
        UNSPECIFIED,  ///< Unspecified.
        INT,          ///< Integer.
        FLOAT,        ///< Float.
        STRING        ///< String.
    };

    /// Message ID's.
    enum
    {
        ID_LAST       ///< Last ID.
    };

    /// Returns the target type; this method is deprecated in Abaqus 6.6, and
    /// its use should be replaced by getTypeName().
    Type getType() const { return m_type; }

    /// Returns the name of the target type.
    virtual QString getTypeName() const = 0;

    /// Sets the target of this target object.
    ///< Target.
    void setTarget(QObject* target)
    {
        m_target = target;
    }

    /// Returns the target of this target object.
    QObject* getTarget() const { return m_target; }

    /// Sets the message ID of this target object.
    ///< Message ID.
    void setSelector(QByteArray msgId)
    {
        m_msgId = msgId;
    }

    /// Returns the message ID of this target object.
    QByteArray getSelector() const { return m_msgId; }

    /*
    // Message handler for handling value change from the associated widget.
    int onCmdValue(FXObject* sender, FXSelector sel, void* ptr);

    // Message handler for handling value update to the associated widget.
    int onUpdValue(FXObject* sender, FXSelector sel, void* ptr);
    */
protected:

    /// Associates the data with an integer variable.
    ///< Variable to be associated with.
    void connect(int& value)
    {
        m_type = INT; m_data = &value;
    }

    /// Associates the data with a floating-point variable.
    ///< Variable to be associated with.
    void connect(double& value)
    {
        m_type = FLOAT; m_data = &value;
    }

    /// Associates the data with a string variable.
    ///< Variable to be associated with.
    void connect(QString& value)
    {
        m_type = STRING; m_data = &value;
    }

    // Data members
    Type m_type;                       // 8, 2 ///< Target type.
    void* m_data;                      // 16, 2 ///< Target data.
    QObject* m_target;                 // 24, 3 ///< Target.
    QByteArray m_msgId;                // 32, 8 ///< Message ID.
};


#endif  // #ifdef afxC_SAMTarget_h
