#ifndef clsxpListDouble_h
#define clsxpListDouble_h

// Begin local includes

#include <cowListDouble.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxpListDouble : public cowListDouble
{
public:
	inline clsxpListDouble() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpListDouble(int sz) : cowListDouble(sz), m_ClsUid(clsUid::AllocateUid()) {};

	clsxpListDouble& operator=(const cowListDouble& rhs);

	clsxpListDouble(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	// cowListDouble m_Array;
	clsUid m_ClsUid;
};

inline bool operator==(const clsxpListDouble& a, const clsxpListDouble& b) { return a.IsEqual(b); }
inline bool operator!=(const clsxpListDouble& a, const clsxpListDouble& b) { return !(a.IsEqual(b)); }

clsxpListDouble clsxpListDoubleFromCow(const cowListDouble& cow);

#define CLS_ATTR_xpListDouble(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListDoubleT)
#define CLS_ATTR_xpListDouble_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListDoubleT)

#endif