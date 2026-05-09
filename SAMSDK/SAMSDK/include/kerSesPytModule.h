/* -*- mode: c++ -*- */
#ifndef kerSesPytModule_h
#define kerSesPytModule_h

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

class kerSesPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    kerSesPytModule();
    ~kerSesPytModule();

    virtual void DefineConstants();

    //
    // Methods
    omuPrimitive* NumberFormat(omuArguments& args);
    //

    static omuPrimitive* DummyMethod(omuArguments& args);
    static omuPrimitive* Sum(omuArguments& args);
    static omuPrimitive* DegreeToRadian(omuArguments& args);
    static omuPrimitive* RadianToDegree(omuArguments& args);

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
protected:

private:
    void RegisterMathFunctions();
};


#endif  // #ifdef ker_SesPytModule_h
