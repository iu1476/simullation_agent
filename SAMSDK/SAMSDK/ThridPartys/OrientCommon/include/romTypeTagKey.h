#ifndef romTypeTagKey_h
#define romTypeTagKey_h

// Begin local includes

#include <typTypeTag.h>

// end local includes

inline void GetKey(unsigned int* buffer, const typTypeTag& key)
{
	buffer[0] = key;
};

#endif