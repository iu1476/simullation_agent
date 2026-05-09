/* -*- mode: c++ -*- */
#ifndef nexException_h
#define nexException_h

//
// Includes
//

// Begin local includes

#include <cowCOW.h>
#include <QString>
#include <typTypeTag.h>
#include <nexExceptionHandling.h>
#include <clsIntCOW.h>
#include <clsUid.h>

//
// Constants
//

// Macros for use in type tables.
//    This macro goes in the <fac>_TypeTable.C file.
//
#define NEX_EXCEPTION_TT(NAME, BASE)\
    {\
        typ_ExceptionTT,\
        TYP_TIX_ ## BASE,\
        #NAME\
    }

// makes the above macro usable for the base class (nexException) itself
#define TYP_TIX_typNONE typNONE

// Sometimes we had ODT exceptions in the same fac as other
// non-ODT classes.  The database would get changed if we changed
// the TYP_TIX values, but leaving them the same, means that you
// need to have blank entries in the fac_TypeTable.C file. The
// following macro inserts a blank. The arg, n, is just in case
// you want to keep track of the numbers, eg. NEX_BLANK_TT(0xa)
#define NEX_BLANK_TT(n)\
    {\
        typ_ErrorTT,\
        typNONE,\
        NULL\
    }


//
// Class definition
//

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class nexException
{
public:
    virtual ~nexException();

    // default impl is UserReport + file & line no
    virtual QString DeveloperReport() const;

    // default impl is to just call Xdata::AsString()
    virtual QString UserReport() const;

    virtual QString AsString() const = 0;

    // These two are needed in the IPC so that we can throw
    // an exception received across the IPC
    virtual void Propagate() const = 0;
    virtual nexException* Copy() const = 0;

    void Throw(char const* fname, int line_no);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

protected:
    nexException()
        : m_FromFile(), m_FromLine(0)
    { }

private:
    QString  m_FromFile;  // filename where exception was raised
    int         m_FromLine;  // line num where exception was raised

public:

    // Messaging/Database interface
    nexException(const clsReadVisitor&);
    static void CowDtor(clsIntCOW*);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

// For those classes (cmdC_Reply,pyt_ExceptionValue) that need to
// hang onto exception objects
COWCOW2_DECL(nexException, cowVirtual);


#endif  // #ifdef nexException_h