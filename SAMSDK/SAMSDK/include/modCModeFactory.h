/* -*- mode: c++ -*- */
#ifndef modCModeFactory_h
#define modCModeFactory_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Forward Declarations
//

class modCMode;
class QString;

// Begin local includes

//
// Class definition
//

class modCModeFactory
{
public:
    //
    // Destructor.
    //
    virtual ~modCModeFactory();

    //
    // The meat of the object. This method will create a procedure mode based
    // on the given name.
    //

    // mode name
    virtual modCMode* MakeProcedure(const QString&) const;

protected:
    //
    // simple implementation of the constructor.
    // this object should not be instantiated.
    //
    modCModeFactory() {};

};


#endif  // #ifdef modCModeFactory_h