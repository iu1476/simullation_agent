/*   -*- mode: c++ -*-   */
#ifndef kprCLabelsBitMap_h
#define kprCLabelsBitMap_h

///////////////////////////////////////////////////////////////////////////////
//

// Includes

// Begin local includes

// Forward declarations

#include <cowMapUint2Int.h>
#include <thrThreadSingleton.h>

// Class definition

class kprCLabelsBitMap : public thrThreadSingleton<kprCLabelsBitMap>
{
    friend class thrThreadSingleton<kprCLabelsBitMap>;
    friend class thrThrSingletonRegistry;

public:

    ~kprCLabelsBitMap();
    int Value(uint) const;
    static int Finalize();

private:

    kprCLabelsBitMap();
    cowMapUint2Int bitMap;
};

#endif /* kprCLabelsBitMap_h */