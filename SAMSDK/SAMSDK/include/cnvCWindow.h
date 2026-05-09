/*   -*- mode: c++ -*-   */
#ifndef cnvCWindow_h
#define cnvCWindow_h

#include <typTypeTag.h>
#include <clsUid.h>

//
// Forward Declarations.
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


class cnvCWindow
{
public:
    cnvCWindow() { }

    // Destructor 
    ~cnvCWindow() { }

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    bool IsA(typTypeTag) const;

    cnvCWindow(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};


#endif /* cnvCWindow_h */