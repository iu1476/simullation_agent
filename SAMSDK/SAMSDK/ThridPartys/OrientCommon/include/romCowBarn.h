#ifndef romCowBarn_h
#define romCowBarn_h

// Begin local includes
#include <typTypeTag.h>

#include <cowCountedHld.h>

//#include <rfm_Platform.h>

#include <clsPTrie.h>
#include <clsCtorDtorDefs.h>
#include <clsIntCOW.h>
#include <clsClassMetadata.h>

#include <romCidOid.h>
#include <romBarnObjPtr.h>
// End local includes

///////////////////////////////////////////////////////////////////////////////

class romCowBarnStall
{
    friend class romCowBarn;

public:
    romCowBarnStall(typTypeTag cid,
        int oid,
        const clsIntCOW& cow,
        const clsClassMetadata& MD);
    ~romCowBarnStall();

    inline typTypeTag Cid(void) const { return m_Cid; };
    inline int Oid(void) const { return m_Oid; };
    const clsIntCOW& Cow(void) const { return *m_CowPtr; };

private:
    typTypeTag m_Cid;
    int m_Oid;

    // The cow_COW is stored by pointer so that it may be passed to the dtor
    // at the appropriate time.  This can't be accomplished if the cow_COW is
    // deleted at normal object destruction cleanup.  This method is much less
    // costly than having a base class with a virtual destructor.
    clsIntCOW* m_CowPtr;
    const clsClassMetadata& classMD;

    romCowBarnStall();
};

///////////////////////////////////////////////////////////////////////////////

//int Hash(const romBarnObjPtr& key);

///////////////////////////////////////////////////////////////////////////////

typedef cowCountedHld<romCowBarnStall> romCowBarnStallHolder;

CLS_PTRIE_DECL(romBarnObjPtr, romCowBarnStallHolder, romBarnObjPtr::KeySize, romCowBarnObjPtrMap);
CLS_PTRIE_ITER_DECL(romBarnObjPtr, romCowBarnStallHolder, romBarnObjPtr::KeySize, romCowBarnObjPtrMapSIT);
CLS_PTRIE_DECL(romCidOid, romCowBarnStallHolder, romCidOid::KeySize, romCowBarnCidOidMap);
CLS_PTRIE_ITER_DECL(romCidOid, romCowBarnStallHolder, romCidOid::KeySize, romCowBarnCidOidMapSIT);


///////////////////////////////////////////////////////////////////////////////

class romCowBarn
{
public:
    romCowBarn();
    ~romCowBarn();

    const clsIntCOW& Insert(typTypeTag cid,
        int oid,
        const clsIntCOW& cow,
        const clsClassMetadata& MD);

    bool IsPresent(typTypeTag cid, int oid) const;
    bool IsPresent(const clsIntCOW& cow) const;

    const romCowBarnStall& Stall(typTypeTag cid, int oid) const;
    const romCowBarnStall& Stall(const clsIntCOW& cow) const;

    void Clear();
    void CleanStalls();

private:
    romCowBarnObjPtrMap m_ObjPtrMap;
    romCowBarnCidOidMap m_CidOidMap;

    bool m_Clearing;
};

#endif