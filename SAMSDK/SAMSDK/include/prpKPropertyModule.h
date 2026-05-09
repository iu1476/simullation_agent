/* -*- mode: c++ -*- */
#ifndef prpKPropertyModule_h
#define prpKPropertyModule_h

//
// Includes
//

// Begin local includes

#include <mduKModule.h>

#include <matKMaterialModule.h>
#include <prfKProfileModule.h>
#include <sctKSectionModule.h>


//
// Forward declarations
//

class smgSceneManager;


// Class definition

class prpKPropertyModule : public mduKModule
{

public:

    // Constructor and destructor:

    prpKPropertyModule();
    ~prpKPropertyModule();

private:

    // Copy constructor and assignment operator with no definitions:

    prpKPropertyModule(const prpKPropertyModule&);
    prpKPropertyModule& operator=(const prpKPropertyModule&);

public:

    // Interface for module management:

    void Initialize();
    void New();

    // Interface for accessing the singleton class object:

    static prpKPropertyModule& Module() { return (*theModule); }

    // Interface for accessing the scene manager of the module:

    smgSceneManager* GetSceneManager();

    // Interface for data access:

    const matKMaterialModule& MaterialModule() const
    {
        return (materialModule);
    }
    const sctKSectionModule& SectionModule() const
    {
        return (sectionModule);
    }
    const prfKProfileModule& ProfileModule() const
    {
        return (profileModule);
    }

private:

    // Static member:

    static prpKPropertyModule* theModule;	// the singleton class object

    // Members:

    matKMaterialModule  materialModule; 	// Material module
    sctKSectionModule   sectionModule;		// Section module
    prfKProfileModule   profileModule;		// Profile module

};

#endif  // #ifdef prpKPropertyModule_h