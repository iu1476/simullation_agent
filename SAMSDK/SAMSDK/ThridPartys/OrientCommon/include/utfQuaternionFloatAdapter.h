#ifndef utfQuaternionFloatAdapter_h
#define utfQuaternionFloatAdapter_h
/////////////////////////////////////////////
//
// Adapter to utf equivalent
// Do not use! Special cases in odb api.
//

// Begin local includes
#include <utfQuaternionFloat.h>
#include <cowListListFloat.h>
// End local includes

// Forward declarations

class utfQuaternionFloatAdapter : public utfQuaternionFloat
{

public:   
    utfQuaternionFloatAdapter( resDataTypeEnm type,
                                const cowListListFloat& lcs );
    utfQuaternionFloatAdapter( const utfQuaternionFloat& );
    cowListListFloat cosines() const;

private:

};

#endif 
