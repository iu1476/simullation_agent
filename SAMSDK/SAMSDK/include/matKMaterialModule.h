/* -*- mode: c++ -*- */
#ifndef matKMaterialModule_h
#define matKMaterialModule_h

// Includes

// Begin local includes

#include <mduKModule.h>

// Forward declarations
class kmaKPytModule;
class matKXYToolsetClient;
class QString;

// Class definition

class matKMaterialModule : public mduKModule
{

public:

    // Constructor and destructor:

    matKMaterialModule();
    ~matKMaterialModule();

    void SetXYClient();
    matKXYToolsetClient* XYToolsetClient() { return  xyToolsetClient; }

    ///////////////////////////////////////////////
    // Module interface for activation/deactivation
    virtual void Initialize(void);
    virtual void New();        // respond to New menupick and reinit held state

    static matKMaterialModule* Module() { return theModule; }

private:

    // Copy constructor and operators with no definitions:
    matKMaterialModule(const matKMaterialModule&);
    matKMaterialModule& operator=(const matKMaterialModule&);
    int operator==(const matKMaterialModule&) const;
    int operator!=(const matKMaterialModule&) const;

private:

    // Static member:

    static matKMaterialModule* theModule;  // the sole object of this class

    kmaKPytModule* materialPytModule;
    matKXYToolsetClient* xyToolsetClient;    // Client for xy plotting toolset
};

#endif  // #ifdef matK_MaterialModule_h