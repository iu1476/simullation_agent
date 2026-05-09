/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSetNameChecker.h
//
// Description: Contains the singleton (the canned template version)
//              to hold the aif setnames and ensure no name clashes


#ifndef aifSetNameChecker_h
#define aifSetNameChecker_h


//
// Includes
//


// Begin local includes
#include <omiSingleton.h>
#include <cowMapString2Uint.h>

//
// Forward declarations
//
class QString;

//
// Class definition
//

class aifSetNameChecker: public omiSingleton<aifSetNameChecker>
{

    friend class omiSingleton<aifSetNameChecker>;


 public:

    // Destructor
    ~aifSetNameChecker();

    // To reset the containers
    void Clear();

    // Append the name to existing names
    // Return false and no append if name exists

    bool AppendElset(const QString& name, bool warning = true );
    bool AppendNset(const QString& name, bool warning = true );
    bool AppendSurface(const QString& name, bool warning = true );

    bool ElsetIsMember( const QString& name );

  private:

    // Constructor
    aifSetNameChecker();

    cowMapString2Uint elsets;
    cowMapString2Uint nsets;
    cowMapString2Uint surfaceSets;

};

#endif  // #ifdef aifSetNameChecker_h
