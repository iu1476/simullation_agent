/* -*- mode: c++ -*- */
#ifndef mmgGButtonMethodImpl_h
#define mmgGButtonMethodImpl_h

//
// Begin Local Includes
//
#include <QObject>
#include <modCButtonMethodImpl.h>

//
// Forward Declarations
//
class modCStepStateInfo;
class mdmCMouseInfo;
class mmgGDisambiguateMethodImpl;
class SAMPromptArea;


//
// Class definition
//

class mmgGButtonMethodImpl : public modCButtonMethodImpl
{
    friend class mmgGDisambiguateMethodImpl;

public:

    // Constructors, Destructor
    mmgGButtonMethodImpl(
        const cowListString& regNameList,
        const cowListString& mb3NameList,
        const cowListString& aliases,
        int _defChoice = 1,
        bool _onlyValueChanged = false
    );

    mmgGButtonMethodImpl(
        const cowListString& regNameList,
        const cowListString& mb3NameList,
        const cowListString& aliases,
        const QString& prompt,
        int _defChoice = 1,
        bool _onlyValueChanged = false
    );

    ~mmgGButtonMethodImpl();

    //
    // Standard methods
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const  modCStepStateInfo*);
    virtual void ExternalValueChanged(const  modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const  mdmCMouseInfo*);

    static void onCmdBtnActivate(QObject* w);

    //  called by mmgGfinalize to delete static data
    static void Finalize();


private:

    SAMPromptArea* promptArea; // 128, 16

    int defChoice; // 136, 34
    bool isSuspended; // 140
    bool group1Added; // 141
    bool resentMB2; // 142
    int myNum; // 144, 36
    int aliasSlotNumber; // 148, 37
    QString prompt; // 152, 19; 160, 20
    bool onlyValueChanged; // 168

    void SetupGroup1();
    void ClearGroup1();
    void SetupAliases();
    void RemoveAliases();

    //  Static callback functions

    // callbacks
    static void OptionSelectionProc(void*, void*);
    static void DoneProc(void*, void*);

    mmgGDisambiguateMethodImpl* disambiguateMthd; // 176, 22

};

#endif  // #ifdef mmgGButtonMethodImpl_h