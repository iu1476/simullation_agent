#ifndef romCidOid_h
#define romCidOid_h

// Begin local includes

#include <typTypeTag.h>

// End local includes

class romCidOid
{
public:
    romCidOid() : m_ClassId(typNONE), m_Oid(-1) { };
    romCidOid(typTypeTag classID, int oid) : m_ClassId(classID), m_Oid(oid) { };
    romCidOid(const romCidOid& v) : m_ClassId(v.m_ClassId), m_Oid(v.m_Oid) { };

    inline typTypeTag Cid(void) const { return m_ClassId; };
    inline int         Oid(void) const { return m_Oid; };

    friend inline int operator==(const romCidOid& lhs, const romCidOid& rhs);
    friend inline int operator<(const romCidOid& lhs, const romCidOid& rhs);
    friend inline int operator>(const romCidOid& lhs, const romCidOid& rhs);

    //inline void Display(FILE* fp) const { fprintf(fp, "romCidOid - %08x %d", m_ClassId, m_Oid); };

    enum { KeySize = 2 };

private:
    friend void GetKey(unsigned int* buffer, const romCidOid& key);

    typTypeTag m_ClassId;
    int m_Oid;
};

inline int operator==(const romCidOid& lhs, const romCidOid& rhs)
{
    return lhs.m_ClassId == rhs.m_ClassId && lhs.m_Oid == rhs.m_Oid;
}

inline int operator!=(const romCidOid& lhs, const romCidOid& rhs)
{
    return !operator==(lhs, rhs);
}

inline int operator<(const romCidOid& lhs, const romCidOid& rhs)
{
    if (lhs.m_ClassId < rhs.m_ClassId)
    {
        return 1;
    }
    else if (lhs.m_ClassId > rhs.m_ClassId)
    {
        return 0;
    }
    else
    {
        return lhs.m_Oid < rhs.m_Oid;
    }
}

inline int operator>(const romCidOid& lhs, const romCidOid& rhs)
{
    if (lhs.m_ClassId > rhs.m_ClassId)
    {
        return 1;
    }
    else if (lhs.m_ClassId < rhs.m_ClassId)
    {
        return 0;
    }
    else
    {
        return lhs.m_Oid > rhs.m_Oid;
    }
}

inline int Hash(const romCidOid& key)
{
    return key.Cid() ^ key.Oid();
}

// Support for cls_PTrie collection.

inline void GetKey(unsigned int* buffer, const romCidOid& key)
{
    buffer[0] = key.m_Oid;
    buffer[1] = key.m_ClassId;
};

#endif