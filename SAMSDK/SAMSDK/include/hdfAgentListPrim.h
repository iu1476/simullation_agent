#ifndef hdfAgentListPrim_h
#define hdfAgentListPrim_h

// Begin local includes
#include <typTypeTag.h>
#include <clsAgentListPrim.h>
#include <hdf5.h>
// End local includes

class clsWriteVisitor;

template <class V>
class hdfAgentListPrim : public clsAgentListPrim<V>
{
public:
	hdfAgentListPrim(hid_t group_id, int mode, int columns = 1);

	virtual ~hdfAgentListPrim();

	virtual int Size(void) const;
	virtual int Columns(void) const;

	virtual int Snap(void);
	virtual void Flush(void);

	virtual void Store(int base, int len, const V* data);
	virtual int Fetch(int base, int len, V* data);

	virtual void RefCountInc(void);
	virtual void RefCountDec(void);
	virtual int  GetRefCount(void) const;

	virtual int ReadOnly(void) const;

	virtual void RegisterPC(clsPC* pc) const;

private:
	int mode;
	int m_RefCount;

	hid_t data_id;

	int m_Size;
	int m_Columns;

	//clsPC m_PCListAnchor;

	// Disabled.
	hdfAgentListPrim<V>& operator=(const hdfAgentListPrim<V>&);
	hdfAgentListPrim(const hdfAgentListPrim<V>&);
};

#endif