/* -*- mode: c++ -*- */
#ifndef modCFlipFlopStep_h
#define modCFlipFlopStep_h

//
// Begin Local Includes
//
#include <modCStep.h>
#include <modCStepReceiver.h>
//
// Forward Declarations.
//
class modCProcedure;
class modCMethodFactory;
//
// Class definition
//

class modCFlipFlopStep : public modCStep, public modCStepReceiver
{
public:
    // Constructors, Destructor

    // if data is forced to commit an asynchronous message is sent to
    // the gui causing the step's CommitData method to be called.
    // When this method is called the value changed message will be sent
    // to the kernel with the latest values.

    modCFlipFlopStep() {};

    modCFlipFlopStep(
        modCProcedure* _procedure,
        const QString& _s1name,                // primary step name
        const QString& _s2name,                // secondary step name
        modCStep* _s1,                    // primary step 
        modCStep* _s2,                    // secondary step 
        int _sequence = 0,
        bool _stopFlip = false,
        bool _commitOnFlip = false         // force data commit when flipping
    );
    ~modCFlipFlopStep();

    // Member functions
    //
    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    // inheritted StepReceiver methods
    void StepTerminated(const modCStep&);
    void StepAbort(const modCStep&);
    virtual void StepValueChanged(const modCStep&);

    virtual bool ValidateInput();
    virtual void SuspendOption();
    virtual void ResumeOption();
    //
    // Method Receiver interface
    //
    // Done is a required interface. must be implemented it is called when the
    // alternate button is pressed and will flip the steps
    //
    virtual void Done(modCMethod*);

    static void FlipCB(void*, void*);

    // reimplement backup so flipped step can control backup
    virtual int Backup();

    //Mthd to end the mode successfully 
    virtual void EndMode();

    //Mthd to check first step
    virtual bool FirstStep(const modCStep&);

    // Clear highlighted entities.  Does not refresh the scene.
    // Clear highlights for both steps
    //
    virtual void ClearHighlights() const;
    virtual void setOptBtnLabels(
        const QString& s1OptLabel, 
        const QString& s1OptAlias,
        const QString& s2OptLabel, 
        const QString& s2OptAlias
    );
    QString getPrompt() const;

    void disableFlip() { flipDisabled = true; }

    void ExecuteFlip();

protected:

    // Set steps (used by region selection steps.)
    void SetSteps(modCStep* _s1,                    // primary step 
        modCStep* _s2                     // secondary step name
    );

    // Was primary step executed?
    bool UsePrimary() const { return usePrimary; }

    // Set the step names
    virtual void SetStepNames(const QString& s1Name, const QString& s2Name);

    bool       usePrimary;   // 56 indicator if executing primary or secondary
    QString    step1Name;  // 64, 8; 72, 9 save primary step name entered on construction
    QString    step2Name;  // 80, 10; 88, 11 save secondary step name entered on construction
    QString    step1OptAlias; // 96, 12; 104, 13
    QString    step2OptAlias; // 112, 14; 120, 15
    QString    step1OptLabel; // 128, 16; 136, 17
    QString    step2OptLabel; // 144, 18; 152, 19

    modCStep* step1; // 160, 20 save primary step  entered on construction
    modCStep* step2; // 168, 21 save secondary step  entered on construction
    modCProcedure* procedure; // 176, 22

private:

    bool stopFlip; // 184
    bool flipDisabled; // 185
    bool flipped; // 186
    bool commitOnFlip; // 187 triggers the commit method when flipping

    // indicates that CommitData was called so wait for value changed before
    // flipping
    bool sentCommit; // 188
};


#endif  // #ifdef modCFlipFlopStep_h