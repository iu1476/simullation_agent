#ifndef clsxpBtreeString2Uint_h
#define clsxpBtreeString2Uint_h

// Begin local includes

#include <cowBtreeStringUint.h>


#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>


// End local includes
class clsReadVisitor;
class clsWriteVisitor;

class clsxpBtreeString2Uint
{
public:
	inline clsxpBtreeString2Uint() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxpBtreeString2Uint(const cowBtreeStringUint& m) : m_Map(m), m_ClsUid(clsUid::AllocateUid()) {};

	clsxpBtreeString2Uint(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	inline bool Remove(const QString& key) { return m_Map.Remove(key); };
	inline bool InsertUnlessMember(const QString& key, const uint& val) { return m_Map.InsertUnlessMember(key, val); };
	inline const uint& ConstGet(const QString& key) const { return m_Map.ConstGet(key); };
	inline uint& Get(const QString& key) { return m_Map.Get(key); };
	inline bool IsMember(const QString& key) const { return m_Map.IsMember(key); };
	inline int  Size() const { return m_Map.Size(); };
	inline bool IsEmpty() const { return m_Map.IsEmpty(); };
	inline void Clear() { m_Map.Clear(); };
	const cowBtreeStringUint& ConstMap() const { return m_Map; }
	cowBtreeStringUint& Map() { return m_Map; }

private:
	cowBtreeStringUint m_Map;
	clsUid m_ClsUid;
};

#define CLS_ATTR_xpBtreeString2Uint(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2UintT) 
#define CLS_ATTR_xpBtreeString2Uint_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2UintT)

#endif
