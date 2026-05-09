#ifndef resInvariant_h
#define resInvariant_h

// Begin local includes
#include <cowCOW.h>
//#include <cow_List.h>
#include <utfResEnum.h>
#include <typTypeTag.h>

#include <clsUid.h>
#include <clsIntCOW.h>

#include <resInvariantEnmPEList.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class resInvariant
{
public:
    inline resInvariant() : m_ClsUid(clsUid::AllocateUid()) {};

    inline int Size() const { return invariant.Size(); };
    inline bool IsEmpty() const { return invariant.IsEmpty(); };

    inline void Append(const resInvariantEnm& enm) { resInvariantEnmPE temp(enm); invariant.Append(temp); };
    //inline void Append(const resInvariant& list) { invariant.Append(inv.invariant); };

    void AppendUnlessMember(const resInvariantEnm& enm);
    void AppendUnlessMember(const resInvariant& list);

    inline bool IsMember(const resInvariantEnm& inv) const { return invariant.IsMember(resInvariantEnmPE(inv)); };
    //inline void RemoveMember(const resInvariantEnm& inv) { invariant.RemoveMember(resInvariantEnmPE(inv)); };

    inline void ClearAll() { invariant.ClearAll(); };

    //inline resInvariantEnm Get(int i) { return invariant.Get(i).GetValue(); };
    inline resInvariantEnm ConstGet(int i) const { return invariant.ConstGet(i); };

    inline QString Label(int i) const { return  resInvariantEnmPE(invariant.ConstGet(i)).GetString(); };

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database methods
    resInvariant(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    inline bool operator==(const resInvariant& rhs) const { return this == &rhs || invariant == rhs.invariant; };

private:
    resInvariantEnmPEList invariant;

    clsUid m_ClsUid;
};

COWCOW_DECL(resInvariant);

#endif