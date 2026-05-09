#ifndef korCOutputKey_gen_h
#define korCOutputKey_gen_h

/////////////////////////////////////
//  This is generated source code  //
//     DO NOT MODIFY DIRECTLY      //
/////////////////////////////////////

/* Begin local includes */
#include <korCOutputKey.h>
/* End local includes */

typedef int korCComponentKey;

#define korC_procedureKeySize  1
#define korC_requestKeySize    2
#define korC_elementKeySize    2
#define korC_attributeKeySize 1


class korCProcedureKey : public korCOutputKey
{
public:
    korCProcedureKey() :korCOutputKey(korC_procedureKeySize, m_ival) {};
    korCProcedureKey(const int& ival) :korCOutputKey(korC_procedureKeySize, m_ival)
    {
        Set(ival);
    }
    korCProcedureKey(const korCProcedureKey& ckey) :korCOutputKey(korC_procedureKeySize, m_ival)
    {
        SetMembers(ckey);
    }
    korCProcedureKey(const int* pval) :korCOutputKey(korC_procedureKeySize, m_ival)
    {
        SetMulti(pval);
    }
    korCProcedureKey operator&(const korCProcedureKey& rhs)
    {
        korCProcedureKey resultant(*this);
        resultant.And(rhs);
        return resultant;
    }
    korCProcedureKey operator|(const korCProcedureKey& rhs)
    {
        korCProcedureKey resultant(*this);
        resultant.Or(rhs);
        return resultant;
    }
    korCProcedureKey operator^(const korCProcedureKey& rhs)
    {
        korCProcedureKey resultant(*this);
        resultant.Xor(rhs);
        return resultant;
    }
    inline bool IsAllProcedures() const;
    inline bool IsLinearDynamics() const;
    inline bool IsEigenvalue() const;
    inline bool IsExplicit() const;
    inline bool IsPerturbation() const;
    inline bool IsModalDynamics() const;
    inline bool IsNoSparse() const;
    inline bool IsSensorAllowed() const;
protected:
    int m_ival[korC_procedureKeySize];
};

class korCRequestKey : public korCOutputKey
{
public:
    korCRequestKey() :korCOutputKey(korC_requestKeySize, m_ival) {};
    korCRequestKey(const int& ival) :korCOutputKey(korC_requestKeySize, m_ival)
    {
        Set(ival);
    }
    korCRequestKey(const korCRequestKey& ckey) :korCOutputKey(korC_requestKeySize, m_ival)
    {
        SetMembers(ckey);
    }
    korCRequestKey(const int* pval) :korCOutputKey(korC_requestKeySize, m_ival)
    {
        SetMulti(pval);
    }
    korCRequestKey operator&(const korCRequestKey& rhs)
    {
        korCRequestKey resultant(*this);
        resultant.And(rhs);
        return resultant;
    }
    korCRequestKey operator|(const korCRequestKey& rhs)
    {
        korCRequestKey resultant(*this);
        resultant.Or(rhs);
        return resultant;
    }
    korCRequestKey operator^(const korCRequestKey& rhs)
    {
        korCRequestKey resultant(*this);
        resultant.Xor(rhs);
        return resultant;
    }
    inline bool IsAllRequests() const;
    inline bool IsRadiation() const;
    inline bool IsNodeTable() const;
    inline bool IsElementTable() const;
    inline bool IsOdb() const;
    inline bool IsNodal() const;
    inline bool IsElemental() const;
    inline bool IsNeedsComponents() const;
    inline bool IsContact() const;
    inline bool IsModal() const;
    inline bool IsExtreme() const;
    inline bool IsPrintedOutput() const;
    inline bool IsResponse() const;
    inline bool IsOdbGroup() const;
    inline bool IsEnergy() const;
    inline bool IsXplContact() const;
    inline bool IsFilOutput() const;
    inline bool IsHistory() const;
    inline bool IsSensorsAllowed() const;
protected:
    int m_ival[korC_requestKeySize];
};

class korCElementKey : public korCOutputKey
{
public:
    korCElementKey() :korCOutputKey(korC_elementKeySize, m_ival) {};
    korCElementKey(const int& ival) :korCOutputKey(korC_elementKeySize, m_ival)
    {
        Set(ival);
    }
    korCElementKey(const korCElementKey& ckey) :korCOutputKey(korC_elementKeySize, m_ival)
    {
        SetMembers(ckey);
    }
    korCElementKey(const int* pval) :korCOutputKey(korC_elementKeySize, m_ival)
    {
        SetMulti(pval);
    }
    korCElementKey operator&(const korCElementKey& rhs)
    {
        korCElementKey resultant(*this);
        resultant.And(rhs);
        return resultant;
    }
    korCElementKey operator|(const korCElementKey& rhs)
    {
        korCElementKey resultant(*this);
        resultant.Or(rhs);
        return resultant;
    }
    korCElementKey operator^(const korCElementKey& rhs)
    {
        korCElementKey resultant(*this);
        resultant.Xor(rhs);
        return resultant;
    }
    inline bool IsAllElements() const;
    inline bool IsSurfaceTypes() const;
protected:
    int m_ival[korC_elementKeySize];
};

class korCAttributesKey : public korCOutputKey
{
public:
    korCAttributesKey() :korCOutputKey(korC_attributeKeySize, m_ival) {};
    korCAttributesKey(const int& ival) :korCOutputKey(korC_attributeKeySize, m_ival)
    {
        Set(ival);
    }
    korCAttributesKey(const korCAttributesKey& ckey) :korCOutputKey(korC_attributeKeySize, m_ival)
    {
        SetMembers(ckey);
    }
    korCAttributesKey(const int* pval) :korCOutputKey(korC_attributeKeySize, m_ival)
    {
        SetMulti(pval);
    }
    korCAttributesKey operator&(const korCAttributesKey& rhs)
    {
        korCAttributesKey resultant(*this);
        resultant.And(rhs);
        return resultant;
    }
    korCAttributesKey operator|(const korCAttributesKey& rhs)
    {
        korCAttributesKey resultant(*this);
        resultant.Or(rhs);
        return resultant;
    }
    korCAttributesKey operator^(const korCAttributesKey& rhs)
    {
        korCAttributesKey resultant(*this);
        resultant.Xor(rhs);
        return resultant;
    }
protected:
    int m_ival[korC_attributeKeySize];
};

inline bool korCProcedureKey::IsAllProcedures() const
{
    return (m_ival[0] & 0x7ffffff);
}

inline bool korCProcedureKey::IsLinearDynamics() const
{
    return (m_ival[0] & 0x6000b8);
}

inline bool korCProcedureKey::IsEigenvalue() const
{
    return (m_ival[0] & 0x1300);
}

inline bool korCProcedureKey::IsExplicit() const
{
    return (m_ival[0] & 0xc0004);
}

inline bool korCProcedureKey::IsPerturbation() const
{
    return (m_ival[0] & 0x37013b8);
}

inline bool korCProcedureKey::IsModalDynamics() const
{
    return (m_ival[0] & 0xb8);
}

inline bool korCProcedureKey::IsNoSparse() const
{
    return (m_ival[0] & 0x4c193b8);
}

inline bool korCProcedureKey::IsSensorAllowed() const
{
    return (m_ival[0] & 0x9fecc7);
}

inline bool korCRequestKey::IsAllRequests() const
{
    return (m_ival[0] & 0xffffffff || m_ival[1] & 0x3ff);
}

inline bool korCRequestKey::IsRadiation() const
{
    return (m_ival[0] & 0x3c0);
}

inline bool korCRequestKey::IsNodeTable() const
{
    return (m_ival[0] & 0x7fff);
}

inline bool korCRequestKey::IsElementTable() const
{
    return (m_ival[0] & 0xfefe8000 || m_ival[1] & 0xff);
}

inline bool korCRequestKey::IsOdb() const
{
    return (m_ival[0] & 0x867910fc || m_ival[1] & 0x1b7);
}

inline bool korCRequestKey::IsNodal() const
{
    return (m_ival[0] & 0x603f);
}

inline bool korCRequestKey::IsElemental() const
{
    return (m_ival[0] & 0x7e8000 || m_ival[1] & 0x8c);
}

inline bool korCRequestKey::IsNeedsComponents() const
{
    return (m_ival[0] & 0x26d255a9 || m_ival[1] & 0x81);
}

inline bool korCRequestKey::IsContact() const
{
    return (m_ival[0] & 0xe0000000 || m_ival[1] & 0x33);
}

inline bool korCRequestKey::IsModal() const
{
    return (m_ival[0] & 0x1c00);
}

inline bool korCRequestKey::IsExtreme() const
{
    return (m_ival[0] & 0x400020);
}

inline bool korCRequestKey::IsPrintedOutput() const
{
    return (m_ival[0] & 0x20020501);
}

inline bool korCRequestKey::IsResponse() const
{
    return (m_ival[0] & 0x200010 || m_ival[1] & 0x82);
}

inline bool korCRequestKey::IsOdbGroup() const
{
    return (m_ival[0] & 0x861810cc || m_ival[1] & 0x35);
}

inline bool korCRequestKey::IsEnergy() const
{
    return (m_ival[0] & 0x18800000);
}

inline bool korCRequestKey::IsXplContact() const
{
    return (m_ival[1] & 0x30);
}

inline bool korCRequestKey::IsFilOutput() const
{
    return (m_ival[0] & 0x48040a02);
}

inline bool korCRequestKey::IsHistory() const
{
    return (m_ival[0] & 0x4900088 || m_ival[1] & 0xa1);
}

inline bool korCRequestKey::IsSensorsAllowed() const
{
    return (m_ival[0] & 0x100008);
}

inline bool korCElementKey::IsAllElements() const
{
    return (m_ival[0] & 0xffffffff || m_ival[1] & 0x7ffff);
}

inline bool korCElementKey::IsSurfaceTypes() const
{
    return (m_ival[1] & 0x17800);
}

#endif // !defined korC_OutputKey_gen_h