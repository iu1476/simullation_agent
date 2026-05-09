#ifndef clsxpListString_h
#define clsxpListString_h

// Begin local includes

#include <cowListString.h>


#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes
class clsReadVisitor;
class clsWriteVisitor;

class clsxpListString : public cowListString
{
public:
	inline clsxpListString() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpListString(const QString& item) : cowListString(item), m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpListString(const cowListString& list) : cowListString(list), m_ClsUid(clsUid::AllocateUid()) {};

	clsxpListString& operator=(const cowListString& rhs);

	clsxpListString(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	clsUid m_ClsUid;
};

inline bool operator==(const clsxpListString& a, const clsxpListString& b) { return a.IsEqual(b); };
inline bool operator!=(const clsxpListString& a, const clsxpListString& b) { return !(a.IsEqual(b)); }

clsxpListString clsxpListStringFromCow(const cowListString& cow);


#define CLS_ATTR_xpListString(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListStringT)
#define CLS_ATTR_xpListString_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListStringT)

#endif
