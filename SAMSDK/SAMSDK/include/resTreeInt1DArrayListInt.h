#ifndef resTreeInt1DArrayListInt_h
#define resTreeInt1DArrayListInt_h

// Begin local includes

#include <cowMap.h>
#include <cowBtreeInt2ListInt.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>
#include <resMapInt2Uid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class resTreeInt1DArrayListInt
{
	friend class resTreeInt1DArrayListIntIT;

public:
	inline resTreeInt1DArrayListInt() : m_ClsUid(clsUid::AllocateUid()) {};

	resTreeInt1DArrayListInt(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	void Clear();
	bool Remove(const int& key);
	bool Insert(const int& key, const cowListInt& val);

	inline const cowListInt& ConstGet(const int& key) const { return m_Map.ConstGet(key); };
	inline cowListInt& Get(const int& key) { return m_Map.Get(key); };
	inline bool IsMember(const int& key) const { return m_Map.IsMember(key); };
	inline int Size() const { return m_Map.Size(); };
	inline bool IsEmpty() const { return m_Map.IsEmpty(); };

private:
	cowBtreeInt2ListInt m_Map;
	resMapInt2Uid m_UidMap;
	clsUid m_ClsUid;
};

class resTreeInt1DArrayListIntIT
{
public:
	inline resTreeInt1DArrayListIntIT(const resTreeInt1DArrayListInt& col) : m_Iter(col.m_Map) {};

	void First() { m_Iter.First(); };
	void Next() { m_Iter.Next(); };
	void Last() { m_Iter.Last(); };
	void Previous() { m_Iter.Previous(); };
	const cowListInt& CurrentValue() const { return m_Iter.CurrentValue(); }
	const int& CurrentKey() const { return m_Iter.CurrentKey(); }
	bool IsDone() const { return m_Iter.IsDone(); };

private:
	cowBtreeInt2ListIntSIT m_Iter;
};

typedef resTreeInt1DArrayListIntIT resTreeInt1DArrayListIntSIT;


#define RES_ATTR_TreeInt1DArrayListInt(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, clsColMapInt2ListIntT) 
#define RES_ATTR_TreeInt1DArrayListInt_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, clsColMapInt2ListIntT)

#endif
