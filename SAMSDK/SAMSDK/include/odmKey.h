/*  -*- mode: c++ -*-  */
#ifndef odmKey_h
#define odmKey_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <colShared.h>
#include <odmKeyRef.h>
#include <QString>

//
// SECTION: Forward declarations
//
//
// SECTION: Class definition
//

enum odmKeyTypeEnm
{
    odm_VARIABLE_KEY,
    odm_CUT_KEY,
    odm_BC_KEY,
    odm_REGION_KEY,
    odm_CSYS_KEY,
    odm_STATUS_KEY,
    odm_FREE_BODY_KEY,
    odm_UNKNOWN_KEY
};


class odmKey : public colShared
{
public:
    odmKey(odmKeyTypeEnm key_type);
    virtual ~odmKey();

    virtual bool operator==(const odmKey&) const;
    virtual bool operator!=(const odmKey&) const;
    virtual int operator-(const odmKey& rhs) const;
    virtual int Compare(const odmKey& rhs) const;
    virtual bool IsNull() const;
    virtual odmKey* DeepCopy() const;

    void SetAssociatedKey(const odmKeyRef& key)
    {
        m_associatedKey = key;
    }

    const odmKeyRef& AssociatedKey() const
    {
        return m_associatedKey;
    }

    odmKeyRef& AssociatedKey()
    {
        return m_associatedKey;
    }

    bool HasAssociatedKey() const
    {
        return !m_associatedKey.IsNull();
    }

    void SetKeyType(odmKeyTypeEnm typ) { m_keyType = typ; }

    odmKeyTypeEnm KeyType() const { return m_keyType; }
    virtual QString DescribeKey(int level, int shift) const;
protected:
    odmKey(const odmKey&);
    odmKey& operator=(const odmKey&);

private:
    odmKeyTypeEnm m_keyType; // 12, 3
    odmKeyRef m_associatedKey; // 16
};

#endif /* odmKey_h */