/* -*- mode: c++ -*- */
#ifndef modCCompositeStep_h
#define modCCompositeStep_h

//
// Begin Local Includes
//
#include <modCStep.h>
#include <modCStepReceiver.h>
#include <cowListString.h>
#include <cowList.h>


//
// Forward Declarations.
//
class modCProcedure;
class modCMethodFactory;

typedef modCStep* stepP;

// list typedefs
COWLIST_ITER_DECL(stepP, StepListType)


//
// Class definition
//

class modCCompositeStep : public modCStep, public modCStepReceiver
{
public:
    // Constructors, Destructor

    modCCompositeStep(
        modCProcedure* _procedure,
        const QString& stepName,
        int _numSteps,
        int _sequence = 0
    );
    ~modCCompositeStep();

    // Member functions
    //
    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    // inheritted StepReceiver methods

    //  StepTerminated should be implemented in the derived composte step to
    //  check which step terminated and place the next step into the step array
    //  by calling AddStep.  It should then call the base class StepTerminated
    //  so subsuquent execution of steps will take place.

    void StepTerminated(const modCStep&);
    void StepAbort(const modCStep&);
    virtual void StepValueChanged(const modCStep&) = 0;

    virtual bool ValidateInput();
    virtual void SuspendOption();
    virtual void ResumeOption();

    // reimplement backup so composite step can control backup
    virtual int Backup();

    virtual void Done(modCMethod*);

    // Set step name
    void SetStepName(const QString& s);

    //Mthd to end the mode successfully 
    virtual void EndMode();

    //Mthd to check first step
    virtual bool FirstStep(const modCStep&);


    // Clear highlighted entities.  Does not refresh the scene.
    // Clear steps in array
    //
    virtual void ClearHighlights() const;
    virtual QString getPrompt() const;


protected:

    //
    //  AddStep called after construction of composite step and before
    //  execution to place first step into step array.
    //  Execute will execute the first step in the array and when StepTerminate
    //  is called the next step to be executed shopuld be added.  
    //  Subsuquent steps are then executed untill all steps
    //  in the array executes.
    //
    void AddStep(modCStep*, const QString& name = QString());
    // ReplaceStep is necessary to re-use steps in a procedure which
    // uses looping mode. There is no need to create another step and add
    // to the list of steps for this case, the existing step can be
    // simply replaced.
    void ReplaceStep(modCStep*, const char* = 0);

private:
    cowListString stepNames; // 56 step names used for prompts
    modCStep** steps; // 88 step array
    QString sname; // 96, 12; 104, 13
    modCProcedure* procedure; // 112, 14
    int numSteps; // 120, 30
    int maxNumSteps; // 124, 31
    int ctr; // 128, 32
    StepListType stepsToDelete; // 136, 34
};

#endif  // #ifdef modCCompositeStep_h