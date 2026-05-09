#ifndef ddrProductAddOnList_h
#define ddrProductAddOnList_h

// Begin local includes
#include <cowList.h>
#include <ddrProductAddOn.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

COWLIST_DECL(ddrProductAddOnConst, ddr1DArrayListProductAddOnConst)

class clsReadVisitor;
class clsWriteVisitor;

class ddrProductAddOnList
{
public:
	inline ddrProductAddOnList() : m_ClsUid(clsUid::AllocateUid()) {};

	ddrProductAddOnList(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	// This list of methods may need to be extended.  I've only provided
	// what was used when this class was written.
	inline unsigned int Size() const { return m_List.Length(); };
	inline ddrProductAddOnConst& Get(unsigned int i) { return m_List.Get(i); };
	inline void Append(const ddrProductAddOnConst& item) { m_List.Append(item); };

private:
	ddr1DArrayListProductAddOnConst m_List; // 0
	clsUid m_ClsUid; // 32
};

#define DDR_ATTR_ProductAddOnList(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT) 
#define DDR_ATTR_ProductAddOnList_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT)

#endif