#ifndef romAgentListPrim_h
#define romAgentListPrim_h

// Begin local includes
#include <typTypeTag.h>
#include <clsAgentListPrim.h>
#include <rfmHandle.h>
// End local includes

class romTransporter;
class clsWriteVisitor;

template <class V, class A>
class romAgentListPrim : public clsAgentListPrim<V>
{
public:
	romAgentListPrim(romTransporter& transporter, int oid);
	romAgentListPrim(romTransporter& transporter, int oid, const rfmHandle& handle, int columns = 1);

	inline rfmHandle Handle(void) { return m_Array.Handle(); };
	inline void Clear(void) { m_Array.Truncate(0); }

	virtual ~romAgentListPrim();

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
	int m_RefCount; // 8, 2

	romTransporter& m_Transporter; // 16, 2
	A m_Array;

	int m_Oid; // 40, 10
	int m_Columns; // 44, 11

	// Disabled.
	romAgentListPrim<V, A>& operator= (const romAgentListPrim<V, A>&);
	romAgentListPrim(const romAgentListPrim<V, A>&);
};

#endif