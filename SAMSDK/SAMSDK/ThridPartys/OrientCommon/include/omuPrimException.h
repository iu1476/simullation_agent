/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omuPrimException.h
//
//
// This file contains the definition of the omuPrimException class. This
// class adds a traceback (held as a string) and derives from the
// ipc_Reply base class.
// This class was added for propagating qry exceptions to the gui side
// of the application
//

#ifndef omuPrimException_h
#define omuPrimException_h

//
// Includes
//

// Begin local includes


#include <omuPrimitive.h>
#include <nexException.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class omuPrimException : public omuPrimitive
{
public:

    //
    // Constructors, Destructor
    //
    omuPrimException() :omuPrimitive('E'), m_Exception(0) { }

    omuPrimException(const nexException& pythonException, const QString& traceback);


    virtual ~omuPrimException();

    virtual omuPrimitive* Copy() const;
    omuPrimException(const omuPrimException&);
    omuPrimException& operator=(const omuPrimException&);
    // 
    // Member functions
    //
    QString GetTraceback() const { return m_Traceback; }
    nexException* GetException() const { return m_Exception; }
    void Propagate();

    // Return a String object in python syntax for
   // this object. This interface is used for printing
   // and journaling.
    virtual QString AsString(int depth = 0) const;

    //
    // Equality operator.
    //
    virtual bool operator==(const omuPrimitive&) const;
    bool operator!=(const omuPrimitive&) const;

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor*);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

protected:

private:
    QString  m_Traceback;
    nexException* m_Exception;

public:

    // Messaging/Database interface
    omuPrimException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef omuPrimException_h