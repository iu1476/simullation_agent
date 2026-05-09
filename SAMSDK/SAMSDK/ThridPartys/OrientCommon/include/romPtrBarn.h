#ifndef romPtrBarn_h
#define romPtrBarn_h

// Begin local includes
#include <typTypeTag.h>

#include <cowCountedHld.h>

//#include <rfm_Platform.h>

#include <clsPTrie.h>

#include <romCidOid.h>
#include <romBarnObjPtr.h>
// End local includes

class romTransporter;

///////////////////////////////////////////////////////////////////////////////

class romPtrBarnStall
{
    friend class romPtrBarn;

public:
    romPtrBarnStall(typTypeTag cid,
        int oid,
        const void* ptr);

    inline typTypeTag Cid(void) const { return m_Cid; };
    inline int Oid(void) const { return m_Oid; };
    const void* Ptr(void) const { return m_Ptr; };

private:
    typTypeTag m_Cid;
    int m_Oid;
    const void* m_Ptr;

    romPtrBarnStall();
};

///////////////////////////////////////////////////////////////////////////////

typedef cowCountedHld<romPtrBarnStall> romPtrBarnStallHolder;

CLS_PTRIE_DECL(romBarnObjPtr, romPtrBarnStallHolder, romBarnObjPtr::KeySize, romPtrBarnObjPtrMap);
CLS_PTRIE_DECL(romCidOid, romPtrBarnStallHolder, romCidOid::KeySize, romPtrBarnCidOidMap);
CLS_PTRIE_ITER_DECL(romCidOid, romPtrBarnStallHolder, romCidOid::KeySize, romPtrBarnCidOidMapSIT);

///////////////////////////////////////////////////////////////////////////////

class romPtrBarn
{
public:
    romPtrBarn(romTransporter& transporter);
    ~romPtrBarn();

    const void* Insert(typTypeTag cid, int oid, const void* ptr);

    bool IsPresent(typTypeTag cid, int oid) const;
    bool IsPresent(const void* ptr) const;

    const romPtrBarnStall& Stall(typTypeTag cid, int oid) const;
    const romPtrBarnStall& Stall(const void* ptr) const;

    void Clear();

private:
    void InsertImpl(const romPtrBarnStallHolder& holder);

    bool m_Clearing;

    romTransporter& m_Transporter; // 8, 1
    romPtrBarn* m_Previous; // 16, 2

    romPtrBarnObjPtrMap m_ObjPtrMap; // 24, 6
    romPtrBarnCidOidMap m_CidOidMap; // 56, 14
};

#endif