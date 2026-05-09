/* -*- mode: c++ -*- */
#ifndef mmgGStrategy_h
#define mmgGStrategy_h

//
// Begin Local Includes
//
#include <cowList.h>
#include <cowListString.h>
#include <modCStrategy.h>
#include <modCListPath.h>
#include <SAMPromptArea.h>
#include <omnSimpleCallback.h>
#include <cmdCPrereqExceptions.h>
#include <omuPrimType.h>

//
// Forward Declarartions
//
class modCMethodFactory;
class modCMethodImpl;
class mmgGModeInstaller;
class mmgGStrategy;
class QHBoxLayout;
class QWidget;
class sesCPickGC;
class SAMTupleKeyword;

#define OVERLAY_ID 21
#define FILTER_TOOLBOX_ID 22
#define FILTER_METHOD_ID 23
#define DISAMBIGUATE_METHOD_ID 24
#define CHOICE_METHOD_ID 100
#define COMBO_METHOD_ID 200
#define KEYIN_METHOD_ID 300
#define PROMPT_METHOD_ID 400
#define TOGGLE_METHOD_ID 500
#define ICON_METHOD_ID 600

//
// Class definition
//

typedef mmgGModeInstaller* intallerPtr;

// list typedefs
COWLIST_DECL(intallerPtr, intallerListType)

typedef omnSimpleCallback<mmgGStrategy> noCmdsCB;

class mmgGStrategy : public modCStrategy
{
public:
    // Constructors, Destructor
    ~mmgGStrategy();
    virtual void ModeComplete(); // mode is done
    //
    // Command interface
    //
    virtual void PrintToMessageArea(const QString&);
    virtual modCMethodFactory* GetMethodFactory();

    //
    // Method Event methods.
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

    QString LastPrompt() const { return lastPrompt; }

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

    //interface for gui picking
    virtual void ExecutePickStep(const sesCPickGC* pickArgs, modCPickStep* client);
    virtual void ExecuteLoopPickStep(const sesCPickGC* pickArgs, modCPickStep* client);
    virtual void ExecuteOrderedPickStep(const sesCPickGC* pickArgs, modCPickStep* client);
    virtual void ReexecutePickStep(modCPickStep* client);
    virtual void ClearPickStack();
    virtual void EndPicking();
    virtual void CancelPickStep();
    virtual void SuspendPickStep();
    virtual void ResumePickStep(modCPickStep* client);
    SAMTupleKeyword* GetPickKeyinKw() const { return pickKeyinKw; }
    void SetPickKeyinKw(SAMTupleKeyword* kw) { pickKeyinKw = kw; }

    virtual void ExecuteSketchStep(const omuPrimTuple* sketchArgs, modCPickStep* client);
    virtual void CancelSketchStep();
    virtual void SuspendSketchStep();
    virtual void ResumeSketchStep(modCPickStep* client);
    virtual void EndSketching();
    virtual void DeactivateSketching();
    virtual void ClearSketchStack();
    // context validation method
    virtual void CheckPreReq(const modCModePreReq&) const;

    //
    // Prompt Area interface. Only available at the GUI.
    //
    // add a done proc to the list
    void SetDoneProc(PromptCBProc, void*);
    // remove done proc from list
    void CancelDoneProc(PromptCBProc, void*);
    // resend the done proc since original recipient suspended
    void ResendDoneProc(PromptCBProc, void*);
    // reset the most recent done proc during resume operations
    void ResetDoneProc(PromptCBProc, void*);

    void CancelAllDoneProc();		 // remove all done proc from list


    static mmgGStrategy* Instance();

    //  methods for adding/removing widgets to/from the added input area of gcm

    void AddWidget(QWidget*);
    void RemoveWidget(QWidget*);
    void ResetFocus();
    QWidget* PromptForm();

    static void Finalize();

private:
    mmgGStrategy();

    static void OptionInstallerCB(void*, void*);

    static void OptionMenuCB(void*, void*);

    struct DoneProcElement
    {
        PromptCBProc doneProc;
        void* clientData;
        DoneProcElement* next;
    } *doneprocStack; // 16, 2

    void ContinueInstall() const;
    void PostException(const cmdCPrereqException&) const;


    mmgGModeInstaller** optionBtnInstaller; // 24, 3

    QWidget* promptForm; // 32, 4

    int numWidgetsUsed; // 40, 10
    // Method and data used in keeping track of which option buttons are
    // set and the data needed to set mb3 with the same option button info
    PromptCBProc* procArray; // 48, 6

    void** procData; // 56, 7
    cowListString buttons; // 64
    bool* optionSet; // 96, 12
    int numOptions; // 104, 26
    QString lastPrompt; // 112, 14; 120, 15
    QWidget* focusWidget; // 128, 16
    SAMTupleKeyword* pickKeyinKw; // 136, 17

    intallerListType mb3Installers; // 144, 36
    cowListString mb3btnLabels; // 176
    cowListString mb3btnAliases; // 208

    intallerListType suspend_mb3Installers; // 240
    cowListString suspend_mb3btnLabels; // 272
    cowListString suspend_mb3btnAliases; // 304
};


#endif  // #ifdef mmgGStrategy_h