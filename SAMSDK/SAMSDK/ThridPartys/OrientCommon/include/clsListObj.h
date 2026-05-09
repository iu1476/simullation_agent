#ifndef clsListObj_h
#define clsListObj_h

#include <typTypeTag.h>

#include <cowCOW.h>
#include <cowList.h>

#include <clsPC.h>

#include <clsUid.h>
#include <clsAgentListObj.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class V, class C>
class clsListObj : public clsPC
{
public:
	clsListObj();
	clsListObj(const clsListObj<V, C>& source);
	clsListObj(const clsReadVisitor& rv);
	virtual ~clsListObj();

	void Presize(int size);

	clsListObj<V, C>& operator= (const clsListObj<V, C>& source);

	virtual void DBWrite(const clsWriteVisitor& rv) const;

	virtual typTypeTag DynTypeId() const;
	static  typTypeTag TypeId();
	static  void* Ctor(clsReadVisitor& rv);

	virtual void Flush() const;
	virtual void Detach();

	int Snap(void) const;
	void Release(int index) const;
	void Release(void) const;

	int Size() const;

	void Append(const V& item);
	void Append(V* item);

	const V& ConstGet(int index) const;
	const C& ConstGetCOW(int index) const;

	V& Get(int index);


private:
	typedef clsListObj<V, C> MyClass;

	cowList<C> m_List; // 24

	int m_Dirty; // 56, 14

	clsAgentListObj* m_Agent; // 64, 8

	clsUid m_ClsUid; // 72
};


#define CLSLISTOBJ_DECL(VALUE,NAME) \
COWLIST_DECL(VALUE ## COW,NAME ## LIST); \
typedef clsListObj<VALUE,VALUE ## COW> NAME;

#define CLSLISTOBJ_IMPL(VALUE,NAME) \
COWLIST_IMPL(VALUE ## COW,NAME ## LIST); \
template class clsListObj<VALUE,VALUE ## COW>;

#define CLS_ATTR_LISTOBJ(MEMBER,CLASS) CLS_ATTR_COLOBJ(MEMBER,CLASS,cls_ColListObjT)
#define CLS_ATTR_LISTOBJ_I(MEMBER,CLASS) CLS_ATTR_COLOBJ_I(MEMBER,CLASS,cls_ColListObjT)

#endif