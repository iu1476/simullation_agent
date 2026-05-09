#ifndef clsxpMapString2Float_h
#define clsxpMapString2Float_h

// Begin local includes

#include <cowMapString2Float.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxpMapString2Float
{
public:
	inline clsxpMapString2Float() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpMapString2Float(const cowMapString2Float& m) : m_Map(m), m_ClsUid(clsUid::AllocateUid()) {};

	clsxpMapString2Float(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	inline bool Remove(const QString& key) { return m_Map.Remove(key); };
	inline bool Insert(const QString& key, const float& val) { return m_Map.Insert(key, val); };
	inline const float& ConstGet(const QString& key) const { return m_Map.ConstGet(key); };
	inline float& Get(const QString& key) { return m_Map.Get(key); };
	inline bool IsMember(const QString& key) const { return m_Map.IsMember(key); };
	inline int  Size() const { return m_Map.Size(); };
	inline bool IsEmpty() const { return m_Map.IsEmpty(); };
	inline void Clear() { m_Map.Clear(); };
	const cowMapString2Float& ConstMap() const { return m_Map; }
	cowMapString2Float& Map() { return m_Map; }

private:
	cowMapString2Float m_Map;
	clsUid m_ClsUid;
};

#define CLS_ATTR_xpMapString2Float(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2FloatT) 
#define CLS_ATTR_xpMapString2Float_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2FloatT)

#endif
