/* -*- mode: c++ -*- */
#ifndef itnKInteractionModule_h
#define itnKInteractionModule_h

// Includes

// Begin local includes

#include <mduKModule.h>
/*todo
#include <cnxKConnModule.h>
*/
#include <pyoModule.h>


// Forward declarations

class asoKScene;
class kcoKModelFragment;
class kcoKPytModule;
class kspKModelFragment;
class kspKPytModule;
class smgSceneManager;
class itnKXYToolsetClient;

// Class definition

class itnKInteractionModule : public mduKModule
{

public:

    // Constructor and destructor:

    itnKInteractionModule();
    ~itnKInteractionModule();

    itnKXYToolsetClient* XYToolsetClient() { return  xyToolsetClient; }

    // General interface for the module:
    virtual void Initialize(void);
    virtual void New();        // respond to New menupick and reinit held state

    // Interface for access to the scene information:

    smgSceneManager* GetSceneManager();
    asoKScene* GetCurrentScene();

    // Interface for data access:

    static itnKInteractionModule* Module();
    /*todo
    const cnxKConnModule& ConnModule() const { return connModule; }
    */
private:

    // Copy constructor and assignment operator with no definitions:

    itnKInteractionModule(const itnKInteractionModule&);
    itnKInteractionModule& operator=(const itnKInteractionModule&);

    // Static member:

    static itnKInteractionModule* theModule; // the sole object of this class
    
    // todo, cnxKConnModule connModule;

    itnKXYToolsetClient* xyToolsetClient; // 152, 19


    // Members
    kcoKModelFragment* constFrag; // 160, 20
    // kcoK_PytModule *constMod; martins
    kspKModelFragment* surfPropFrag; // 168, 21
    kspKPytModule* surfPropMod; // 176, 22

};


//
// Inline methods
//

inline itnKInteractionModule* itnKInteractionModule::Module()
{
    return (theModule);
}

#endif  // #ifdef itnKInteractionModule_h
