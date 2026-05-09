/* -*- mode: c++ -*- */
// File Name: skmKSketchModule.h

#ifndef skmKSketchModule_h
#define skmKSketchModule_h

// Begin local includes

#include <mduKModule.h>
#include <omiSingleton.h>

// Forward Declarations
class skmKModeFactory;
class skcKModeFactory;
class skmKPytModule;
class skeSketch;
class skcKPytModule;

class skmKSketchModule
    :   public mduKModule,
        public omiSingleton<skmKSketchModule>
{
    friend class omiSingleton<skmKSketchModule>;
    skmKSketchModule();

public:
    ~skmKSketchModule();
    ///////////////////////////////////////////////
    // Module interface for activation/deactivation
    virtual void Initialize(void);
    virtual void New();        // respond to New menupick and reinit held state
    void ClearSOL();

private:
    ///////////////////////////////////////////////
    // Copy constructor and operators with no definitions:
    skmKSketchModule(const skmKSketchModule&);
    skmKSketchModule& operator=(const skmKSketchModule&);
    int operator==(const skmKSketchModule&) const;
    int operator!=(const skmKSketchModule&) const;

    skmKModeFactory* modeFactory; // 64, 8
    skcKModeFactory* factory;
    skmKPytModule* thePythonModule; // 80, 10
    skcKPytModule* newSketchPythonModule; // 88, 11
};

#endif  // #ifdef skmKSketchModule_h