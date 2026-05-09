#ifndef clsMap2Obj_h
#define clsMap2Obj_h

// Begin local includes

#include <typTypeTag.h>
#include <cowCOW.h>
#include <cowBtree.h>
#include <clsPC.h>
#include <clsUid.h>
#include <clsAgentMapKey2Obj.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class K, class V, class C>
class clsMap2ObjIter;

template <class K, class V, class C>
class clsMap2Obj : public clsPC
{
public:
	clsMap2Obj();
	clsMap2Obj(const clsMap2Obj<K, V, C>& source);
	clsMap2Obj(const clsReadVisitor& rv);
	virtual ~clsMap2Obj();

	clsMap2Obj<K, V, C>& operator= (const clsMap2Obj<K, V, C>& source);

	virtual void DBWrite(const clsWriteVisitor& rv) const;

	virtual typTypeTag DynTypeId() const;
	static  typTypeTag TypeId();
	static  void* Ctor(clsReadVisitor& rv);

	virtual void Flush() const;
	virtual void Detach();

	// Do-nothing unless file is read-only.
	int Snap(void) const;

	// Dirty members are not released.
	void Release(const K& key) const;
	void Release(void) const;

	// New members are dirty.  Duplicate replaces previous.
	bool Insert(const K& key, const V& val);
	bool Insert(const K& key, V* val);

	// Member does _not_ become dirty.
	const V& ConstGet(const K& key) const;

	// Member becomes dirty.
	V& Get(const K& key);

	bool Remove(const K& key);

	inline bool IsMember(const K& key) const { return m_Map.IsMember(key); };

	inline int Size() const { return m_Map.Size(); }

	inline bool IsEmpty() const { return m_Map.IsEmpty(); };

private:
	friend class clsMap2ObjIter<K, V, C>;

	typedef clsMap2Obj<K, V, C> MyClass;

	bool DoInsert(const K& key, const V& val);
	bool DoInsert(const K& key, V* val);

	cowBtree<K, C>  m_Map;
	clsAgentMapKey2Obj<K>* m_Agent; // 56, 7
	int m_Dirty; // 64, 16
	clsUid m_ClsUid;

	// If the COW does not have a value, the LoadCow method should be called 
	// to load the object and replace that object in the map
	const C& LoadCOW(const K&) const;

};

template <class K, class V, class C>
class clsMap2ObjIter
{
public:
	clsMap2ObjIter(const clsMap2Obj<K, V, C>& map);

	inline void First() { m_Iter.First(); };
	inline void Next() { m_Iter.Next(); };
	inline bool IsDone() const { return m_Iter.IsDone(); };

	inline const K& CurrentKey() const { return m_Iter.CurrentKey(); };
	const V& CurrentValue() const;

	// Copy constructors is provided so that 
	// Factory methods can create iterators (i.e. clsMap2Obj<> CreateIterator())
	// However they do not copy the current state of the iterator, they 
	// reset the state. After copying you must call First on the iterator
	clsMap2ObjIter(const clsMap2ObjIter<K, V, C>&);

private:
	const clsMap2Obj<K, V, C>& m_Map;
	cowBtreeIterator<K, C> m_Iter;

	// Disabled.
	clsMap2ObjIter();
	clsMap2ObjIter<K, V, C>& operator= (const clsMap2ObjIter<K, V, C>&);
};

#define CLSMAP2OBJ_DECL(KEY,VALUE,NAME) \
COWBTREE_DECL(KEY,VALUE ## COW,NAME ## MAP); \
typedef clsMap2Obj<KEY,VALUE,VALUE ## COW> NAME;\
COWCOW2_DECL(NAME ## MAP, cowVirtual);\

#define CLSMAP2OBJ_IMPL(KEY,VALUE,NAME) \
COWBTREE_IMPL(KEY,VALUE ## COW,NAME ## MAP); \
template class clsMap2Obj<KEY,VALUE,VALUE ## COW>;\
COWCOW2_IMPL(NAME ## MAP, cowVirtual);

#define CLSMAP2OBJ_ITER_DECL(KEY,VALUE,NAME) \
CLSMAP2OBJ_DECL(KEY,VALUE,NAME); \
typedef clsMap2ObjIter<KEY,VALUE,VALUE ## COW> NAME ## IT;

#define CLSMAP2OBJ_ITER_IMPL(KEY,VALUE,NAME) \
CLSMAP2OBJ_IMPL(KEY,VALUE,NAME); \
template class clsMap2ObjIter<KEY,VALUE,VALUE ## COW>;

#define CLS_ATTR_MAPSTRING2OBJ(MEMBER,CLASS) CLS_ATTR_COLOBJ(MEMBER,CLASS,cls_ColMapString2ObjT)
#define CLS_ATTR_MAPSTRING2OBJ_I(MEMBER,CLASS) CLS_ATTR_COLOBJ_I(MEMBER,CLASS,cls_ColMapString2ObjT)

#define CLS_ATTR_MAPINT2OBJ(MEMBER,CLASS) CLS_ATTR_COLOBJ(MEMBER,CLASS,cls_ColMapInt2ObjT)
#define CLS_ATTR_MAPINT2OBJ_I(MEMBER,CLASS) CLS_ATTR_COLOBJ_I(MEMBER,CLASS,cls_ColMapInt2ObjT)


#endif