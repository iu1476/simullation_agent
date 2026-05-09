/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: itnK_PytModule.h
// 
// Description:
//
//     
//

#ifndef iefKPytModule_h
#define iefKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// Class definition
//

class iefKPytModule : public pyoModule
{
  public:
    // Constructors, Destructor

    iefKPytModule();
    ~iefKPytModule();

    virtual void DefineConstants();

};

#endif  // #ifdef iefKPytModule_h
