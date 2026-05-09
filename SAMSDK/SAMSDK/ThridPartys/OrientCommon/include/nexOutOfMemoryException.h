/*   -*- mode: c++ -*-   */
#ifndef nex_OutOfMemoryException_h
#define nex_OutOfMemoryException_h


// Begin local includes
#include <QString>

#include <cowCOW.h>
#include <nexPrimException.h>
#include <clsTypeAdapter.h>
//

enum nexOutOfMemoryErrEnm
{
    nex_OUT_OF_MEMORY_ERROR,
    nex_MEMORY_LIMIT_REACHED_ERROR
};



class nexOutOfMemoryException : public nexException
{
private:
    QString m_Msg; // 32, 4; 40, 5
    nexOutOfMemoryErrEnm m_Err; // 48, 12
    static QString* m_OutOfMemoryMsgCAE;
    static QString* m_OutOfMemoryMsgGeneric;
public:
    static void SetOutOfMemoryMsgCAE();
    static void SetOutOfMemoryMsgGeneric();
    static QString* GetOutOfMemoryMsgCAE();
    static QString* GetOutOfMemoryMsgGeneric();
    static void CleanOutOfMemoryMsgCAE();
    static void CleanOutOfMemoryMsgGeneric();
    nexOutOfMemoryException(const QString& msg, nexOutOfMemoryErrEnm err);
    nexOutOfMemoryException(nexOutOfMemoryErrEnm err);
    const QString& ErrMsg() const { return m_Msg; }
    nexOutOfMemoryErrEnm ErrorNo() { return m_Err; }
    // default is to call JournalMessage()
    virtual QString AsString() const;
    virtual ~nexOutOfMemoryException();
    virtual void Propagate() const;
    virtual nexException* Copy() const;
    virtual QString JournalMessage() const;
    virtual QString PythonType() const;
    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


    // Messaging/Database interface
    nexOutOfMemoryException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

CLSTYPEADAPTER_DECL(nexOutOfMemoryException, nexOutOfMemoryExceptionAdapter);

// For those classes (cmdCReply, pytExceptionValue) that need to
// hang onto exception objects
COWCOW2_DECL(nexOutOfMemoryException, cowVirtual);

#endif /* nexOutOfMemoryException_h */