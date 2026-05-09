/* -*- mode: c++ -*- */
#ifndef cmdKGuiCient_h
#define cmdKGuiCient_h
//
// Forward Declarations
//

//
// Includes
//

// Begin local includes 

#include <cmdKGuiClntBase.h>


//
// Class definition - cmdKGuiCient
//

class cmdKGuiClient : public cmdKGuiClntBase
{
public:
    // constructor
    cmdKGuiClient();
    // destructor (virtual)
    virtual ~cmdKGuiClient();

private:
    // copy and assignment not provided

    cmdKGuiClient(const cmdKGuiClient&); // explicitly not provided
    cmdKGuiClient& operator=(const cmdKGuiClient&); // explicitly not provided

};

#endif /*cmdKGuiClntBase_h*/