#ifndef romCidPtr_h
#define romCidPtr_h

// Begin local includes

#include <typTypeTag.h>

// End local includes

class romCidPtr
{
public:
	romCidPtr(typTypeTag classID, const void* ptr) : m_ClassId(classID), m_Ptr(ptr) { };
	romCidPtr(const romCidPtr& v) : m_ClassId(v.m_ClassId), m_Ptr(v.m_Ptr) { };

	inline typTypeTag Cid(void) const { return m_ClassId; };
	inline const void* Ptr(void) const { return m_Ptr; };

	friend inline int operator==(const romCidPtr& lhs, const romCidPtr& rhs);

private:
	typTypeTag m_ClassId;
	const void* m_Ptr;
};

inline int operator==(const romCidPtr& lhs, const romCidPtr& rhs)
{
	return lhs.m_ClassId == rhs.m_ClassId && lhs.m_Ptr == rhs.m_Ptr;
}

inline int operator!=(const romCidPtr& lhs, const romCidPtr& rhs)
{
	return !operator==(lhs, rhs);
}

int Hash(const romCidPtr& key);

#endif