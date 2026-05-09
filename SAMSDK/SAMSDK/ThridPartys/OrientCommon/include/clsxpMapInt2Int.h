#ifndef clsxpMapInt2Int_h
#define clsxpMapInt2Int_h

// Begin local includes

#include <cowMapInt2Int.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxpMapInt2Int
{
public:
	inline clsxpMapInt2Int() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpMapInt2Int(const cowMapInt2Int& m) : m_Map(m), m_ClsUid(clsUid::AllocateUid()) {};

	clsxpMapInt2Int(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	inline bool Remove(const int& key) { return m_Map.Remove(key); };
	inline bool Insert(const int& key, const int& val) { return m_Map.Insert(key, val); };
	inline const int& ConstGet(const int& key) const { return m_Map.ConstGet(key); };
	inline int& Get(const int& key) { return m_Map.Get(key); };
	inline bool IsMember(const int& key) const { return m_Map.IsMember(key); };
	inline int  Size() const { return m_Map.Size(); };
	inline bool IsEmpty() const { return m_Map.IsEmpty(); };
	inline void Clear() { m_Map.Clear(); };
	const cowMapInt2Int& ConstMap() const { return m_Map; }
	cowMapInt2Int& Map() { return m_Map; }

private:
	cowMapInt2Int m_Map;
	clsUid m_ClsUid;
};

#define CLS_ATTR_xpMapInt2Int(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2IntT) 
#define CLS_ATTR_xpMapInt2Int_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2IntT)

#endif