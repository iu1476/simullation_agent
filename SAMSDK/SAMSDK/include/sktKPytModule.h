/* -*- mode: c++ -*- */
#ifndef sktKPytModule_h
#define sktKPytModule_h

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

class sktKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    sktKPytModule();
    ~sktKPytModule();

    virtual void DefineConstants();

    //
    // Methods
    // Create a Sketch. 
    omuPrimitive* Sketch(omuArguments&);

    // CREATE A SKETCH TRANSFORM
    omuPrimitive* Transform(omuArguments&);

    // Set the whether to use old snap or not  - internal
    omuPrimitive* OldSnap(omuArguments&);


    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
protected:

private:
    //
    // Members
    //

};


#endif  // #ifdef sktKPytModule_h