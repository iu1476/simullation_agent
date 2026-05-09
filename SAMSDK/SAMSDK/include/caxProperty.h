/* -*- mode: c++ -*- */
#ifndef caxProperty_h
#define caxProperty_h

// Begin local includes
#include <caxStruct.h>

// End local includes


extern "C" {
    
    /// Get a list of properties
    int caxProperty_Append(caxENTITY* pCmp, ///< caxENTITY
                            unsigned int type,///< property kind to check
                            unsigned int instFeatId,
                            caxVoidArray* pVoidLst ///<list of aci properties
                            );
    
} // end of extern C 

#endif // caxProperty_h...
