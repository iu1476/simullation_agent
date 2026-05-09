#ifndef rfmRowRepr_h
#define rfmRowRepr_h

#include <QString>
#include <omiBtree.h>

class rfmRowRepr;
OMIBTREE_DECL(int, rfmRowRepr*, rfmInt2RowReprPtrMap);

class rfmRowImpl;

class rfmRowRepr
{
public:
	rfmRowRepr(rfmRowImpl* impl = 0);
	virtual ~rfmRowRepr();

public:
	rfmRowImpl* GetImpl() const { return m_RowImpl; }
	void SetImpl(rfmRowImpl* impl) { m_RowImpl = impl; }

	inline int Reference(void) const { return m_NextRowIndex; };
	inline int IncReference() { return ++m_NextRowIndex; }
	inline int DecReference() { return --m_NextRowIndex;  }

private:
	int m_NextRowIndex;
	rfmRowImpl* m_RowImpl;
};

#endif