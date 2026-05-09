/* -*- mode: c++ -*- */
#ifndef skcKPytModule_h
#define skcKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>
//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// Class definition
//

class skcKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    skcKPytModule();
    ~skcKPytModule();

    virtual void DefineConstants();
    //
    // Methods
    // Create a Sketch. 
    omuPrimitive* Sketch(omuArguments&);

    // CREATE A SKETCH TRANSFORM
    omuPrimitive* Transform(omuArguments&);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
protected:

private:
    //
    // Members
    //

};


#endif  // #ifdef skcKPytModule_h