#ifndef clsAgentListPrim_h
#define clsAgentListPrim_h

// Begin local includes
#include <typTypeTag.h>

// End local includes

class clsWriteVisitor;
class clsPC;

template <class V> class clsAgentListPrim
{
public:
	virtual ~clsAgentListPrim();

	virtual int Size(void) const = 0;
	virtual int Columns(void) const = 0;

	virtual int Snap(void) = 0;
	virtual void Flush(void) = 0;

	virtual void Store(int base, int len, const V* data) = 0;
	virtual int Fetch(int base, int len, V* data) = 0;

	virtual void RefCountInc(void) = 0;
	virtual void RefCountDec(void) = 0;
	virtual int  GetRefCount(void) const = 0;

	virtual int ReadOnly(void) const = 0;

	virtual void RegisterPC(clsPC* pc) const = 0;

private:
};

#endif