/* -*- mode: c++ -*- */
#ifndef mmgGComboMethodImpl_h
#define mmgGComboMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCComboMethodImpl.h>
//
// Forward Declarations
//
class QObject;
class SAMPromptArea;
class modCStepStateInfo;
class mdmCMouseInfo;

//
// Class definition
//

class mmgGComboMethodImpl : public modCComboMethodImpl
{
public:
    // Constructors, Destructor
    mmgGComboMethodImpl(
        const cowListString& _comboState,
        int choice,
        const QString& widgetAlias,
        int comboSize,
        bool setComboSize
    );

    ~mmgGComboMethodImpl();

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
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

    //  static method to be called to delete the static combo box data
    static void Finalize();

    static void onCmdComboActivated(QObject* w);

    // reset the user data of an executing dialog step
    virtual void ResetData(const cowListString& resetVal, int choice);

private:
    SAMPromptArea* promptArea; // 104, 13
    bool isSuspended;  // 112 guard repeating suspend logic in  cancel
    bool resentMB2; // 113
    int myNum; // 116, 29
    int aliasSlotNumber; // 120, 30

    void PopulateData();

    //  Static callback functions
    static void DoneProc(void*, void*);
};

#endif  // #ifdef mmgGComboMethodImpl_h