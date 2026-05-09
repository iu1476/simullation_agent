/* -*- mode: c++ -*- */
#ifndef lbiKLoadModule_h
#define lbiKLoadModule_h

//
// Includes
//

// Begin local includes

#include <mduKModule.h>
/*todo
#include <ldcKLCModule.h>
*/
//
// Forward declarations
//

class asoKScene;
class smgSceneManager;
class lbiKXYToolsetClient;

//
// Class definition
//

class lbiKLoadModule : public mduKModule
{

public:

    // Constructor and destructor:

    lbiKLoadModule();
    ~lbiKLoadModule();

    lbiKXYToolsetClient* XYToolsetClient() { return  xyToolsetClient; }

private:

    // Copy constructor and assignment operator with no definitions:

    lbiKLoadModule(const lbiKLoadModule&);
    lbiKLoadModule& operator=(const lbiKLoadModule&);

public:

    // Interface for access to the singleton class object:

    static lbiKLoadModule* Module() { return (theModule); }
    // todo, const ldcKLCModule &LCModule() const { return lcModule;}

    // Inherited interface for module management:

    void Initialize();
    void New();

    // Interface for access to the scene information:

    smgSceneManager* GetSceneManager();
    asoKScene* GetCurrentScene();

private:

    // Static member:

    static lbiKLoadModule* theModule;	// the singleton class object
    // todo, ldcKLCModule lcModule;

    // Members for tool set clients:
    lbiKXYToolsetClient* xyToolsetClient;

};

#endif  // #ifdef lbiKLoadModule_h