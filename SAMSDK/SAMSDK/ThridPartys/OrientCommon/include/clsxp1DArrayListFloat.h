#ifndef clsxp1DArrayListFloat_h
#define clsxp1DArrayListFloat_h

// Begin local includes

#include <cowListFloat.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxp1DArrayListFloat : public cowListFloat
{
public:
    inline clsxp1DArrayListFloat() : m_ExternalUid(NULL) {};
    inline clsxp1DArrayListFloat(int sz) : cowListFloat(cowEstimateLength, sz), m_ExternalUid(NULL) {};

    // These constructors should be used when writing temporary objects, that have
    // their UIDs stored in the owner class.
    clsxp1DArrayListFloat(const clsUid& uid)
        : m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    clsxp1DArrayListFloat(const clsUid& uid, int sz)
        : cowListFloat(cowEstimateLength, sz), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    clsxp1DArrayListFloat(const clsUid& uid, const cowListFloat& lst)
        : cowListFloat(lst), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {}

    ~clsxp1DArrayListFloat();

    clsxp1DArrayListFloat& operator=(const cowListFloat& rhs);

    clsxp1DArrayListFloat(const clsReadVisitor& rv, clsUid* externalUid = NULL);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
    clsUid* m_ExternalUid;
};

inline bool operator==(const clsxp1DArrayListFloat& a, const clsxp1DArrayListFloat& b) { return a.IsEqual(b); };
inline bool operator!=(const clsxp1DArrayListFloat& a, const clsxp1DArrayListFloat& b) { return !(a.IsEqual(b)); };

clsxp1DArrayListFloat clsxp1DArrayListFloatFromCow(const cowListFloat& cow);

#define CLS_ATTR_xp1DArrayListFloat(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListFloatT)
#define CLS_ATTR_xp1DArrayListFloat_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListFloatT)

#endif
