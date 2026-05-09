#ifndef resNonActiveClassMap_h
#define resNonActiveClassMap_h

// Begin local includes
#include <QString>
#include <cowMap.h>

#include <resNonActiveClassList.h>

#include <clsUid.h>
#include <clsIntCOW.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>
#include <clsMapString2Uid.h>

// End local includes

COWMAP_ITER_DECL(QString, resNonActiveClassList, resNACM);

class clsReadVisitor;
class clsWriteVisitor;

class resNonActiveClassMap
{
public:
	inline resNonActiveClassMap() : m_ClsUid(clsUid::AllocateUid()) {};

	resNonActiveClassMap(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	bool Remove(const QString& key);
	bool Insert(const QString& key, const resNonActiveClassList& val);

	inline  bool IsMember(const QString& key) const { return m_Map.IsMember(key); };
	inline const resNonActiveClassList& ConstGet(const QString& key) const { return m_Map.ConstGet(key); };
	inline resNonActiveClassList& Get(const QString& key) { return m_Map.Get(key); };
	inline int  Size() const { return m_Map.Size(); }
	inline bool IsEmpty() const { return m_Map.IsEmpty(); };

	void Clear();

private:
	resNACM m_Map;
	clsMapString2Uid m_UidMap;
	clsUid m_ClsUid;
};

#define RES_ATTR_NonActiveClassMap(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ListObjT) 
#define RES_ATTR_NonActiveClassMap_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ListObjT)

#endif