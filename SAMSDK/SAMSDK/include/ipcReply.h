/* -*- mode: c++ -*- */
#ifndef ipcReply_h
#define ipcReply_h

//
// Includes
//

// Begin local includes

#include <cowCOW.h>
#include <nexException.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class ipcReply
{
public:

    //
    // Constructors, Destructor
    //
    ipcReply() : m_Reply(0) { }

    ipcReply(const nexException& exc) : m_Reply(exc) { }

    // In case there are derivations to support different kinds of
    // replies
    virtual ~ipcReply();

    // so can have a cow
    virtual ipcReply* Copy() const;

    //
    // Member functions
    //

        // If the ptr is an exception, this method will throw it
    void ThrowIfException() const 
    {
        if (m_Reply.HasValue())
            m_Reply.ConstGet().Propagate();
    }

    // Accessors: REMEMBER to do a HasValue check first!!
    const nexException& Exception() const { return m_Reply.ConstGet(); }

    // Helpful 
    ipcReply& operator=(int zero) 
    {
        m_Reply = 0;
        return *this;
    }

    bool HasValue() const 
    {
        return m_Reply.HasValue();
    }

    bool IsNull() const 
    {
        return m_Reply.IsNull();
    }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:

private:
    nexExceptionCOW m_Reply;

public:

    // Messaging/Database interface
    ipcReply(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

// So others can have a cow
COWCOW2_DECL(ipcReply, cowVirtual);

#endif  // #ifdef ipcReply_h