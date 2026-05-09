/* -*- mode: c++ -*- */
#ifndef dgbKPytModule_h
#define dgbKPytModule_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <pyoModule.h>


//
// SECTION: Class definition
//

class dgbKPytModule : public pyoModule
{
public:
    virtual ~dgbKPytModule();

    omuPrimitive* Leaf(omuArguments& args);
    omuPrimitive* DisplayGroupLeaf(omuArguments&);

    virtual void DefineConstants();

protected:
    dgbKPytModule(const char*, omuInterfaceObj::methodTable*);

private:

    /////////////////
    // Hidden
    dgbKPytModule(const dgbKPytModule&);
    dgbKPytModule& operator=(const dgbKPytModule&);
};

#endif  // #ifdef dgbKPytModule_h