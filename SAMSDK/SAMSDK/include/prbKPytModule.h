/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: prbKPytModule.h
// 
// Description:
//
//     

#ifndef prbKPytModule_h
#define prbKPytModule_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition for prbKPytModule
//

class prbKPytModule : public pyoModule
{
public:
    prbKPytModule();
    ~prbKPytModule();

    virtual void DefineConstants();

protected:

private:

};

#endif  // #ifdef prbKPytModule_h
