#ifndef resInvariantEnmPEList_h
#define resInvariantEnmPEList_h

// Begin local includes

#include <cowList.h>

#include <utfResEnum.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

COWLIST_DECL(resInvariantEnmPE, resIEPL);

class clsReadVisitor;
class clsWriteVisitor;

class resInvariantEnmPEList
{
public:
	inline resInvariantEnmPEList() : m_ClsUid(clsUid::AllocateUid()) {};

	resInvariantEnmPEList(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	// This list of methods may need to be extended.  I've only provided
	// what was used when this class was written.
	inline bool IsMember(const resInvariantEnmPE& item) const { return m_List.IsMember(item); };
	inline const resInvariantEnmPE& ConstGet(unsigned int i) const { return m_List.ConstGet(i); };
	inline int Size() const { return m_List.Length(); };
	inline bool IsEmpty() const { return m_List.IsEmpty(); };
	inline void Append(const resInvariantEnmPE& enm) { m_List.Append(enm); };
	inline void AppendUnlessMember(const resInvariantEnmPE& enm) { m_List.AppendUnlessMember(enm); };
	inline void ClearAll() { m_List.Clear(); };

	inline bool operator==(const resInvariantEnmPEList& rhs) const { return this == &rhs || m_List == rhs.m_List; };

private:
	resIEPL m_List;
	clsUid m_ClsUid;
};

#define RES_ATTR_InvariantEnmPEList(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT) 
#define RES_ATTR_InvariantEnmPEList_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT)

#endif