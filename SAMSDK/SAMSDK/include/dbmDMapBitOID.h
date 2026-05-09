#ifndef dbmDMapBitOID_h
#define dbmDMapBitOID_h

// Begin local includes

#include <dbmOOID.h>

#define odd(n) ((n) & 1)

inline bool cowMapBit(const dbmOOID& key, int /* b is unused */)
{
    // want to have repeatable, roughly equal probablility
    // of returning true or false, so hash over the range of 2
    // which will return 0 or 1
    return bool(odd(key.Seq()));
}

#endif // dbmD_mapBitOID_h
