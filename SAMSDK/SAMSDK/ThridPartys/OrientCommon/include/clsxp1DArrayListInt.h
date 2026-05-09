#ifndef clsxp1DArrayListInt_h
#define clsxp1DArrayListInt_h

// Begin local includes

#include <cowListInt.h>
#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

// End local includes
class clsxp1DArrayListInt : public cowListInt
{
public:
    inline clsxp1DArrayListInt() : m_ExternalUid(NULL) {};
    inline clsxp1DArrayListInt(int sz) : cowListInt(cowEstimateLength, sz), m_ExternalUid(NULL) {};

    // These constructors should be used when writing temporary objects, that have
    // their UIDs stored in the owner class.
    inline clsxp1DArrayListInt(const clsUid& uid)
        : m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    inline clsxp1DArrayListInt(const clsUid& uid, int sz)
        : cowListInt(cowEstimateLength, sz), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    clsxp1DArrayListInt(const clsUid& uid, const cowListInt& lst)
        : cowListInt(lst), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {}

    ~clsxp1DArrayListInt();

    clsxp1DArrayListInt& operator=(const cowListInt& rhs);

    clsxp1DArrayListInt(const clsReadVisitor& rv, clsUid* externalUid = NULL);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
    clsUid* m_ExternalUid;
};

inline bool operator==(const clsxp1DArrayListInt& a, const clsxp1DArrayListInt& b) { return a.IsEqual(b); };
inline bool operator!=(const clsxp1DArrayListInt& a, const clsxp1DArrayListInt& b) { return !(a.IsEqual(b)); };

clsxp1DArrayListInt clsxp1DArrayListIntFromCow(const cowListInt& cow);

#define CLS_ATTR_xp1DArrayListInt(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListIntT)
#define CLS_ATTR_xp1DArrayListInt_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListIntT)

#endif