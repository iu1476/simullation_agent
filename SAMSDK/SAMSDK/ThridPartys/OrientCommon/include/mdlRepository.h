/* -*- mode: c++ -*- */
#ifndef mdlRepository_h
#define mdlRepository_h
//
// Forward Declarations
//

class mdlRepository;

// Begin local includes
#include <cowCOW.h>
#include <typTypeTag.h>
#include <mdlExtension.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// typedefs
COWCOW2_DECL(mdlRepository,cowVirtual)

//
// Class definition
//

class mdlRepository : public mdlExtension
{
public:

//
// Constructors, Destructor
//
    mdlRepository();
    virtual ~mdlRepository();

//
// Member functions
//
    
    virtual mdlExtension* Copy() const;

    bool IsEmpty() const;

    virtual int Size() const { return 0; }

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:
    static void CowDtor(clsIntCOW* cow);
    mdlRepository(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();
private:
    clsUid m_ClsUid;
};


#endif  // #ifdef mdl_Repository_h
