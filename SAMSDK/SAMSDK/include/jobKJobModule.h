/* -*- mode: c++ -*- */
#ifndef jobKJobModule_h
#define jobKJobModule_h

// Includes

// Begin local includes

#include <mduKModule.h>

// Forward declarations
class asoKScene;
class mdzKModelEvents;
// Class definition

class jobKJobModule : public mduKModule
{
public:
    
    jobKJobModule();
    ~jobKJobModule();

    static jobKJobModule* Module() { return theModule; }
    // General interface for the module:
    virtual void Initialize(void);
    virtual void New();        // respond to New menupick and reinit held state

    // Interface for access to the scene information:
    // current scene
    asoKScene* GetCurrentScene();

private:
    // Copy constructor and operators with no definitions:
    jobKJobModule(const jobKJobModule&);
    jobKJobModule& operator=(const jobKJobModule&);
    int operator==(const jobKJobModule&) const;
    int operator!=(const jobKJobModule&) const;

    // Static member:
    mdzKModelEvents* modelEvents;
    static jobKJobModule* theModule;  // the sole object of this class

    // Data members
};

#endif  // #ifdef jobKJobModule_h