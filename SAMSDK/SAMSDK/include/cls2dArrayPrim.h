#ifndef cls2dArrayPrim_h
#define cls2dArrayPrim_h

// Begin local includes

#include <typTypeTag.h>

#include <clsUid.h>
#include <clsArrayPrim.h>
#include <clsAgentListPrim.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class V>
class cls2dArrayPrim : public clsArrayPrim<V>
{
public:
	cls2dArrayPrim();
	cls2dArrayPrim(const cls2dArrayPrim<V>& source);
	cls2dArrayPrim(const clsReadVisitor& rv);
	virtual ~cls2dArrayPrim();

	cls2dArrayPrim<V>& operator= (const cls2dArrayPrim<V>& source);

	virtual void DBWrite(const clsWriteVisitor& rv) const;

	static  void* Ctor(clsReadVisitor& rv);

	void SetWidth(int w) { m_Width = w; }
	int  Width() const { return m_Width; }
	void Append(const V& item);
	void AppendBlock(const V* data, int len);

	const V& ConstGet(int row, int column = 0) const;

	V& Get(int row, int column = 0);

	void Release() const;

private:

	void Prune(int index);

	typedef cls2dArrayPrim<V> MyClass;

	clsArrayPrimBuffer<V>* GetBuffer(int index);
	int m_Width;

};

#define CLS2DARRAYPRIM_DECL(TYPE, NAME)\
typedef cls2dArrayPrim<TYPE> NAME;

#define CLS_ATTR_2DARRAYPRIM(MEMBER, CLASS, COLTYPE) CLS_ATTR_COLOBJ(MEMBER, CLASS, COLTYPE)
#define CLS_ATTR_2DARRAYPRIM_I(MEMBER, CLASS, COLTYPE) CLS_ATTR_COLOBJ_I(MEMBER, CLASS, COLTYPE)

#endif