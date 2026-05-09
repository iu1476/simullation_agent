/* -*- mode: c++ -*- */

// Begin Local Includes
#include <cowListInt.h> 
#include <cowListString.h> 
#include <sesCPickGC.h>
#include <modCListPath.h>

class modCMethodFactory;
class modCMethodImpl;
class modCModePreReq;
class modCPickStep;
class omuPrimitive;
class omuPrimNumber;
class omuPrimTuple;

class modCStrategy
{
public:
    // Typedefs, enum, and structs:

    typedef void (*CBProc)(		// callback procedure
        void*,		//   client data
        void*		//   callback data
        );
    virtual ~modCStrategy();

    //
    // mode is done, tell anyone who needs to
    // know.
    virtual void ModeComplete() = 0;

    //
    // Command interface
    //
    virtual void PrintToMessageArea(const QString&) = 0;

    virtual modCMethodFactory* GetMethodFactory() = 0;

    //
    // Event reporting mechanism - method state.
    // Method that doesn't need a hi/lo range check
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* defaults,
        const omuPrimitive* aliasName,
        modCMethodImpl*
    ) = 0;

    // overloaded install method with a list of choices
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* defaults,
        modCMethodImpl*,
        const QString& prompt,
        int defChoice,
        bool _onlyValueChanged,
        const omuPrimitive* aliases
    ) = 0;

    // overloaded install method for the "Button" method
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* regBtnNames,
        const omuPrimitive* mb3BtnNames,
        modCMethodImpl*,
        const QString& prompt,
        int defChoice,
        bool _onlyValueChanged,
        const omuPrimitive* aliases
    ) = 0;

    //  overloaded install method with a hi/lo range check
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* defaults,
        const omuPrimNumber& _low,
        const omuPrimNumber& _high,
        const omuPrimNumber& _lowInclusive,
        const omuPrimNumber& _highInclusive,
        const omuPrimitive* aliasName,
        modCMethodImpl*,
        int defChoice = 1,
        bool emptyMb2ok = false,
        int numCol = 20,
        double fill = 0.0,
        int maxSz = -1
    ) = 0;

    // overloaded install method for toggle button
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* defaults,
        modCMethodImpl*,
        const cowListInt& _toggleState,
        const omuPrimitive* aliases
    ) = 0;


    virtual void MethodCanceled(const modCMethodImpl*) = 0;
    virtual void MethodSuspend(const modCMethodImpl*) = 0;
    virtual void MethodResume(const modCMethodImpl*) = 0;
    virtual void CommitData(const modCMethodImpl*) = 0;

    /// Method to reset state on executing method
    virtual void MethodReset(
        const omuPrimitive* values,
        modCMethodImpl*
    ) = 0;

    //
    // Interface to the prompt.
    //
    virtual void EnableBackup(bool) = 0;
    virtual void EnableCancel(bool) = 0;
    virtual void SetButtonState(bool) = 0;
    virtual void SetPrompt(const QString&) = 0;
    virtual void ClearPrompt() = 0;


    //
    // Interface to the GuiLock
    //
    virtual void UnlockGui()const = 0;
    virtual void LockGui()const = 0;

    //
    // Interface to the options button in the prompt area( 2 versions).
    //
    virtual void SetPromptOption(int, const QString&, const QString&, const QString&) = 0;
    virtual void SetPromptOption(int, const QString&, const QString&, CBProc, void*) = 0;

    // Interface to add mode installer to mb3 popup.  Procedure should be sub, nested or interupt.
    // Use null value for procType to remove mb3
    virtual void SetMB3Installer(
        int procType, const QString& procName, const QString& btnLabel, const QString& btnAlias) = 0;
    virtual void SuspendMB3Installer(
        int procType, const QString& procName, const QString& btnLabel, const QString& btnAlias) = 0;
    virtual void ResumeMB3Installer(
        int procType, const QString& procName, const QString& btnLabel, const QString& btnAlias) = 0;

    // Interface to add context-sensitive commands to the mb3 popup.
    // Selection is a list of paths of objects that will serve as targets
    // to the commands.
    virtual void SetMB3Context(const modCListPath& selection) = 0;

    //
    //  interface for getting/setting background color
    //

    // context validation method
    virtual void CheckPreReq(const modCModePreReq&) const = 0;

    //interface for gui picking
    virtual void ExecutePickStep(const sesCPickGC* pickArgs, modCPickStep* client) = 0;
    virtual void ExecuteLoopPickStep(const sesCPickGC* pickArgs, modCPickStep* client) = 0;
    virtual void ExecuteOrderedPickStep(const sesCPickGC* pickArgs, modCPickStep* client) = 0;
    virtual void ReexecutePickStep(modCPickStep* client) = 0;
    virtual void ClearPickStack() = 0;
    virtual void EndPicking() = 0;
    virtual void CancelPickStep() = 0;
    virtual void SuspendPickStep() = 0;
    virtual void ResumePickStep(modCPickStep* client) = 0;

    virtual void ExecuteSketchStep(const omuPrimTuple* sketchArgs, modCPickStep* client) = 0;
    virtual void CancelSketchStep() = 0;
    virtual void SuspendSketchStep() = 0;
    virtual void ResumeSketchStep(modCPickStep* client) = 0;
    virtual void ClearSketchStack() = 0;
    virtual void EndSketching() = 0;
    virtual void DeactivateSketching() = 0;

    modCPickStep* client; // 8, 1


protected:
    modCStrategy() {};
};