#ifndef clsxpListInt_h
#define clsxpListInt_h

// Begin local includes

#include <cowListInt.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxpListInt : public cowListInt
{
public:
	inline clsxpListInt() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpListInt(const int& item) : cowListInt(item), m_ClsUid(clsUid::AllocateUid()) {};

	clsxpListInt& operator=(const cowListInt& rhs);

	clsxpListInt(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	clsUid m_ClsUid;
};

inline bool operator==(const clsxpListInt& a, const clsxpListInt& b) { return a.IsEqual(b); };
inline bool operator!=(const clsxpListInt& a, const clsxpListInt& b) { return !(a.IsEqual(b)); }

clsxpListInt clsxpListIntFromCow(const cowListInt& cow);

#define CLS_ATTR_xpListInt(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListIntT)
#define CLS_ATTR_xpListInt_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListIntT)

#endif
