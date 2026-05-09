/* -*- mode: c++ -*- */
#ifndef ptoCPartAttribute_h
#define ptoCPartAttribute_h

//
// Includes
//

// Begin local includes
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <cowList.h>
#include <QString>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <clsxc1DArrayList.h>


// Forward declarations

class rgnCRegion;
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class ptoCPartAttribute
{

public:

    ptoCPartAttribute();
    virtual ~ptoCPartAttribute();

    virtual ptoCPartAttribute* Copy() const = 0;
    virtual rgnCRegion& RegionRef() = 0;
    virtual const rgnCRegion& RegionRef() const = 0;
    virtual bool IsSuppressed() const = 0;

    // if reinf attribute, then it wont be involved in overlap calculations
    bool IsReinforcement()const { return isReinforcement; }
    bool& IsReinforcement() { return isReinforcement; }

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    static void* Ctor(clsReadVisitor& rv);
    ptoCPartAttribute(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);


protected:
    bool isReinforcement;

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(ptoCPartAttribute, cowVirtual);
CLSxc1DARRAYLIST_DECL(ptoCPartAttributeCOW, ptoCPartAttribute, ptoCPartAttributeArrayImpl);

// Abstract class: do not instantiate

#endif 