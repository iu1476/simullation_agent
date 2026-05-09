#ifndef clsxpMapString2String_h
#define clsxpMapString2String_h

// Begin local includes
#include <cowMapString2String.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

class clsxpMapString2String
{
public:
	inline clsxpMapString2String() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpMapString2String(const cowMapString2String& m) : m_Map(m), m_ClsUid(clsUid::AllocateUid()) {};

	clsxpMapString2String(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	inline bool Remove(const QString& key) { return m_Map.Remove(key); };
	inline bool Insert(const QString& key, const QString& val) { return m_Map.Insert(key, val); };
	inline const QString& ConstGet(const QString& key) const { return m_Map.ConstGet(key); };
	inline QString& Get(const QString& key) { return m_Map.Get(key); };
	inline bool IsMember(const QString& key) const { return m_Map.IsMember(key); };
	inline int  Size() const { return m_Map.Size(); };
	inline bool IsEmpty() const { return m_Map.IsEmpty(); };
	inline void Clear() { m_Map.Clear(); };
	const cowMapString2String& ConstMap() const { return m_Map; }
	cowMapString2String& Map() { return m_Map; }

private:
	cowMapString2String m_Map;
	clsUid m_ClsUid;
};

#define CLS_ATTR_xpMapString2String(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2StringT) 
#define CLS_ATTR_xpMapString2String_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2StringT)

#endif
