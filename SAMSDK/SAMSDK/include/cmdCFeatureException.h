/*   -*- mode: c++ -*-   */
#ifndef cmdCFeatureExceptions_h
#define cmdCFeatureExceptions_h

// Begin local includes

#include <nexCommandException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

enum cmdCFeatureExceptionEnm
{
    cmdC_Feature_None,
    cmdC_Feature_Regeneration_Failed,
    cmdC_Feature_No_Path_Sketch,
    cmdC_Feature_No_Profile_Sketch,
    cmdC_Feature_Sketch_Mismatch,
    cmdC_Feature_Creation_Failed,
    cmdC_Feature_Invalid_Geometry,
    cmdC_Feature_Display_Body,
    cmdC_Feature_Locked_Part,
    cmdC_Feature_Lightweight_Locked,
    //    cmdC_Feature_User_Locked,
    cmdC_Feature_InitialState_Locked,
    cmdC_Feature_Dependency_Cycle,
    cmdC_Feature_Invalid_Constraint,
    cmdC_Feature_Locked_Asm_No_Regen,
    cmdC_Feature_Locked_Assembly,
    cmdC_Feature_Display_Body_In_Region,
    cmdC_Feature_Excluded_Body_In_Region,
    cmdC_Feature_Sketch_Overdefined
};

class cmdCFeatureException : public nexCommandException
{
private:
    cmdCFeatureExceptionEnm m_ErrorType;
    QString               m_ErrorString;

public:

    cmdCFeatureException(cmdCFeatureExceptionEnm ae)
        : m_ErrorType(ae)
    {
    }

    cmdCFeatureException(const QString& str)
        : m_ErrorType(cmdC_Feature_None), m_ErrorString(str)
    {
    }

    virtual ~cmdCFeatureException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    cmdCFeatureExceptionEnm ErrorType() const { return m_ErrorType; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;
    QString DetailedUserReport() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCFeatureException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* cmdCFeatureExceptions_h */