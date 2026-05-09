#ifndef clsxp1DArrayInt_h
#define clsxp1DArrayInt_h

// Begin local includes

#include <cowListInt.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxp1DArrayInt : public cowListInt
{
public:
	inline clsxp1DArrayInt() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxp1DArrayInt(int sz) : cowListInt(sz), m_ClsUid(clsUid::AllocateUid()) {};

	clsxp1DArrayInt& operator=(const cowListInt& rhs);

	clsxp1DArrayInt(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	clsUid m_ClsUid;
};

inline bool operator==(const clsxp1DArrayInt& a, const clsxp1DArrayInt& b) { return a.IsEqual(b); }
inline bool operator!=(const clsxp1DArrayInt& a, const clsxp1DArrayInt& b) { return !(a.IsEqual(b)); }

clsxp1DArrayInt clsxp1DArrayIntFromCow(const cowListInt& cow);

#define CLS_ATTR_xp1DArrayInt(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListIntT)
#define CLS_ATTR_xp1DArrayInt_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListIntT)

#endif
