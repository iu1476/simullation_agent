/* -*- mode: c++ -*- */
#ifndef skmKModeFactory_h
#define skmKModeFactory_h


//
// Begin Local Includes
//
#include <modCModeFactory.h>
#include <QString>

//
// Constants
//

//
// Class definition
//

class skmKModeFactory : public modCModeFactory
{
public:
    skmKModeFactory();
    // Access, Destructor
    static skmKModeFactory* TheFactory();
    // Get the singleton instance of the factory
    ~skmKModeFactory() {};

    //
    // The meat of the object. This method will create 
    // modes based on a name.
    //
    virtual modCMode* MakeProcedure(const QString&) const;

    static void Finalize();

private:
    static skmKModeFactory* TheInstance;   // singleton

};

#endif  // #ifdef skmKModeFactory_h