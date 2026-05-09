#ifndef resTreeString1DArrayListInt_h
#define resTreeString1DArrayListInt_h

// Begin local includes

#include <cowMap.h>
#include <cowBtreeString2ListInt.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>
#include <clsMapString2Uid.h>

// End local includes

class QString;
class clsReadVisitor;
class clsWriteVisitor;

class resTreeString1DArrayListInt
{
	friend class resTreeString1DArrayListIntIT;

public:
	inline resTreeString1DArrayListInt() : m_ClsUid(clsUid::AllocateUid()) {};

	resTreeString1DArrayListInt(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	void Clear();
	bool Remove(const QString& key);
	bool Insert(const QString& key, const cowListInt& val);

	inline const cowListInt& ConstGet(const QString& key) const { return m_Map.ConstGet(key); };
	inline cowListInt& Get(const QString& key) { return m_Map.Get(key); };
	inline bool IsMember(const QString& key) const { return m_Map.IsMember(key); };
	inline int Size() const { return m_Map.Size(); };
	inline bool IsEmpty() const { return m_Map.IsEmpty(); };

private:
	cowBtreeString2ListInt m_Map;
	clsMapString2Uid m_UidMap;
	clsUid m_ClsUid;
};


class resTreeString1DArrayListIntIT
{
public:
	inline resTreeString1DArrayListIntIT(const resTreeString1DArrayListInt& col) : m_Iter(col.m_Map) {};

	void First() { m_Iter.First(); };
	void Next() { m_Iter.Next(); };
	void Last() { m_Iter.Last(); };
	void Previous() { m_Iter.Previous(); };
	const cowListInt& CurrentValue() const { return m_Iter.CurrentValue(); }
	const QString& CurrentKey() const { return m_Iter.CurrentKey(); }
	bool IsDone() const { return m_Iter.IsDone(); };

private:
	cowBtreeString2ListIntSIT m_Iter;
};

typedef resTreeString1DArrayListIntIT resTreeString1DArrayListIntSIT;


#define RES_ATTR_TreeString1DArrayListInt(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ListIntT) 
#define RES_ATTR_TreeString1DArrayListInt_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ListIntT)

#endif