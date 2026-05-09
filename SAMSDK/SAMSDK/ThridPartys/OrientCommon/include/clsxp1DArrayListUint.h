#ifndef clsxp1DArrayListUint_h
#define clsxp1DArrayListUint_h

// Begin local includes

#include <cowListUint.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxp1DArrayListUint : public cowListUint
{
public:
    inline clsxp1DArrayListUint() : m_ExternalUid(NULL) {};
    inline clsxp1DArrayListUint(int sz) : cowListUint(cowEstimateLength, sz), m_ExternalUid(NULL) {};

    // These constructors should be used when writing temporary objects, that have
    // their UIDs stored in the owner class.
    inline clsxp1DArrayListUint(const clsUid& uid)
        : m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    inline clsxp1DArrayListUint(const clsUid& uid, int sz)
        : cowListUint(cowEstimateLength, sz), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    clsxp1DArrayListUint(const clsUid& uid, const cowListUint& lst)
        : cowListUint(lst), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {}

    ~clsxp1DArrayListUint();

    clsxp1DArrayListUint& operator=(const cowListUint& rhs);
    clsxp1DArrayListUint(const clsReadVisitor& rv, clsUid* externalUid = NULL);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
    clsUid* m_ExternalUid;
};

inline bool operator==(const clsxp1DArrayListUint& a, const clsxp1DArrayListUint& b) { return a.IsEqual(b); };
inline bool operator!=(const clsxp1DArrayListUint& a, const clsxp1DArrayListUint& b) { return !(a.IsEqual(b)); };

clsxp1DArrayListUint clsxp1DArrayListUintFromCow(const cowListUint& cow);

#define CLS_ATTR_xp1DArrayListUint(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListUintT)
#define CLS_ATTR_xp1DArrayListUint_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListUintT)

#endif
