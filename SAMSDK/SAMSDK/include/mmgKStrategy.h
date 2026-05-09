/* -*- mode: c++ -*- */
#ifndef mmgKStrategy_h
#define mmgKStrategy_h


//
// Begin Local Includes
//
#include <modCStrategy.h>
#include <modCListPath.h>
#include <cowMap.h>

//
// Forward Declarartions
//
class modCMethodFactory;
class mmgKModeManagerRole;
class modCStepStateInfo;
class mdmCMouseInfo;
class modCMethodImpl;
class mmgKPickProcedureProxy;

// list/map  typedefs
typedef modCMethodImpl* mthdP;
typedef mmgKPickProcedureProxy* proxyPtr;

COWMAP_ITER_DECL(int, mthdP, num2MthdMap)
COWLIST_DECL(proxyPtr, proxyListType)
//
// Class definition
//

class mmgKStrategy : public modCStrategy
{
public:
    // Constructors, Destructor

    ~mmgKStrategy();

    virtual void ModeComplete(); // mode is done
    //
    // Command interface
    //
    virtual void PrintToMessageArea(const QString&);
    virtual modCMethodFactory* GetMethodFactory();

    //
    // Method event methods.
    //
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* defaults,
        const omuPrimitive* aliasName,
        modCMethodImpl*
    );

    // overloaded install method with a list of choices
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* defaults,
        modCMethodImpl*,
        const QString& prompt,
        int defChoice,
        bool _onlyValueChanged,
        const omuPrimitive* aliases
    );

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
    );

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
    );

    // overloaded install method for toggle button
    virtual void MethodInstalled(
        const QString& name,
        const omuPrimitive* defaults,
        modCMethodImpl*,
        const cowListInt& _toggleState,
        const omuPrimitive* aliases
    );

    virtual void MethodCanceled(const modCMethodImpl*);
    virtual void MethodSuspend(const modCMethodImpl*);
    virtual void MethodResume(const modCMethodImpl*);
    virtual void CommitData(const modCMethodImpl*);

    /// Method to reset state on executing method
    virtual void MethodReset(
        const omuPrimitive* values,
        modCMethodImpl*
    );

    //
    // Interface to the prompt.
    //
    virtual void SetPrompt(const QString&);
    virtual void EnableBackup(bool);
    virtual void EnableCancel(bool);
    virtual void SetButtonState(bool);
    virtual void ClearPrompt();
    //
    // Interface to the options button in the prompt area( 2 versions).
    //
    virtual void SetPromptOption(int, const QString&, const QString&, const QString&);
    virtual void SetPromptOption(int, const QString&, const QString&, CBProc, void*);

    // Interface to add mode installer to mb3 popup.  Procedure should be sub, nested or interupt.
    // Use null values for removal
    virtual void SetMB3Installer(
        int procType, const QString& procName, const QString& btnLabel, const QString& btnAlias);
    virtual void SuspendMB3Installer(
        int procType, const QString& procName, const QString& btnLabel, const QString& btnAlias);
    virtual void ResumeMB3Installer(
        int procType, const QString& procName, const QString& btnLabel, const QString& btnAlias);

    // Interface to add context-sensitive commands to the mb3 popup.
    // Selection is a list of paths of objects that will serve as targets
    // to the commands.
    virtual void SetMB3Context(const modCListPath& selection);

    //
    // Interface to the GuiLock
    //
    virtual void UnlockGui() const;
    virtual void LockGui()const;

    // context validation method
    virtual void CheckPreReq(const modCModePreReq&) const;

    static mmgKStrategy* Instance(mmgKModeManagerRole* role = 0);

    //
    // semi-private interface these methods are meant to be called
    // only by the Mode Manager.
    //
    void StepStateChange(const  modCStepStateInfo* msg);
    void DirectManipulation(const  mdmCMouseInfo* msg);

    //interface for gui picking
    virtual void ExecutePickStep(
        const sesCPickGC* pickArgs, modCPickStep* client);
    virtual void ExecuteLoopPickStep(
        const sesCPickGC* pickArgs, modCPickStep* client);
    virtual void ExecuteOrderedPickStep(
        const sesCPickGC* pickArgs, modCPickStep* client);
    virtual void ReexecutePickStep(
        modCPickStep* client);
    virtual void ClearPickStack();
    virtual void EndPicking();
    virtual void CancelPickStep();
    virtual void SuspendPickStep();
    virtual void ResumePickStep(modCPickStep* client);

    virtual void ExecuteSketchStep(const omuPrimTuple* sketchArgs, modCPickStep* client);
    virtual void CancelSketchStep();
    virtual void SuspendSketchStep();
    virtual void ResumeSketchStep(modCPickStep* client);
    virtual void EndSketching();
    virtual void DeactivateSketching();
    virtual void ClearSketchStack();

    mmgKPickProcedureProxy* pickProcProxy; // 16, 2

private:
    mmgKStrategy(mmgKModeManagerRole*);
    mmgKModeManagerRole* role; // 24, 3
    int numMethods; // 32, 8
    num2MthdMap   mthdMap; // 40
    proxyListType proxyList; // 64, 16
    bool endPicking; // 96
    bool endSketching; // 97
    bool suspendSketching; // 98

    int FindMethodNum(const modCMethodImpl*) const;
};

#endif  // #ifdef mmgKStrategy_h