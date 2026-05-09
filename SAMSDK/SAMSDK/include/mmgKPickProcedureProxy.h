/* -*- mode: c++ -*- */
#ifndef mmgKPickProcedureProxy_h
#define mmgKPickProcedureProxy_h

//
// Begin Local Includes
//
#include <modCPickProcedure.h>
#include <sesCPickGC.h>

class modCPickStep;
class modCToolsetStep;
class smgScene;


typedef modCPickStep* pickStepPtr;
typedef modCToolsetStep* sketchStepPtr;

// list typedefs
COWLIST_DECL(pickStepPtr, pickStepListType)
COWLIST_DECL(sketchStepPtr, sketchStepListType)
//
// Class definition
//

class mmgKPickProcedureProxy : public modCPickProcedure
{
private:
    // Intentionally suppress generation of copy constructor and 
    // assignment operator.
    mmgKPickProcedureProxy(const mmgKPickProcedureProxy&);
    mmgKPickProcedureProxy& operator=(const mmgKPickProcedureProxy&);

public:
    virtual ~mmgKPickProcedureProxy();

    mmgKPickProcedureProxy(bool _removeBtns = false);
    mmgKPickProcedureProxy(const modCModePreReq& pr, bool _removeBtns = false);

    virtual void StepTerminatedHook(const modCStep&);
    virtual void InstallHook(const omuPrimitive*);

    void ClearPickStack();
    void ClearSketchStack();
    void CancelPickStep();
    void CancelSketchStep();
    void DeactivateSketching() { deactivateSketch = true; }
    void EndSketching();
    void processPickArgs(const sesCPickGC& args, bool setSelectionOptions = false);
    void processSketchArgs(const omuPrimTuple& args);
    modCPickStep* getStep();
    modCToolsetStep* getSketchStep();
    bool FirstStep(const modCStep&);
    void ExecutingLoopStep(bool tf) { executingLoopStep = tf; }

private:

    pickStepListType  pickStepList; // 1848, 462
    pickStepListType  delPickStepList; // 1880, 470
    bool executingLoopStep; // 1912
    bool deactivateSketch; // 1913
    sketchStepListType sketchStepList; // 1920, 480
    sketchStepListType delSketchStepList; // 1952, 488
    bool usingSketchArgs; // 1984 
    QString sketchVar; // 1992, 249; 2000, 250
    smgScene* sketchScenePtr; // 2008, 251

};

#endif  // #ifdef mmgKPickProcedureProxy_h

