/* -*- mode: c++ -*- */
#ifndef cmdCReply_h
#define cmdCReply_h

//
// Includes
//

// Begin local includes

#include <ipcReply.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class cmdCReply : public ipcReply
{
public:

    //
    // Constructors, Destructor
    //
    cmdCReply() { }

    cmdCReply(const QString& data)
        :m_Traceback(data)
    { }

    cmdCReply(const nexException& pythonException, const QString& traceback)
        : ipcReply(pythonException), m_Traceback(traceback)
    { }

    virtual ~cmdCReply();

    virtual ipcReply* Copy() const;

    //
    // Member functions
    //
    QString Traceback() const { return m_Traceback; }

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

protected:

private:
    QString  m_Traceback;

public:

    // Messaging/Database interface
    cmdCReply(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef cmdCReply_h