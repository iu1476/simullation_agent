/* -*- mode: c++ -*- */
#ifndef mmgGDialogMethodImpl_h
#define mmgGDialogMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCDialogMethodImpl.h>
#include <QObjectList>
//
// Forward Declarations
//
class modGStepForm;
class modCStepStateInfo;
class mdmCMouseInfo;
class SAMProcedureForm;



//
// Class definition
//

class mmgGDialogMethodImpl : public modCDialogMethodImpl
{
public:
    // Constructors, Destructor
    mmgGDialogMethodImpl(
        const QString& _dbName,
        const omuPrimTuple& _init  // dialog box initial values
    );

    ~mmgGDialogMethodImpl();

    //
    // Standard methods
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    static void onCmdFormValueChanged(void* clntData);
    static void onCmdFormDone(void* clntData);
    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);


    // callback which is called when dialog box is cancelled.  A this pointer
    // is passed in since this is a static

    static void DbCancelProc(void*);

    // callback which is called when backing up dialog step .  A this pointer
    // is passed in since this is a static.  This willin turn call the same
    // backup method that is called when the black arrow is pushed from the
    // prompt line

    static void DbBackupProc(void*);

    // reset the user data of an executing dialog step
    virtual void ResetData(const omuPrimTuple& resetVal);


private:

    bool resentMB2; // 360
    bool isSuspended; // 361
    // callback which is called when dialog box is done and
    // is converted to use tupples
    void DbDoneTuple(const omuPrimTuple&);
    // callback which is called when apply hit in dialog box
    void DbValueChangedTuple(const omuPrimTuple&);

    static void DoneProc(void*, void*);
    /// Packages the form's keywords and targets into a tuple
    void packageData(omuPrimTuple& vals);

    /// Reconstruct the form's keywords and targets from the procedure's tuple.
    void setFormCmdsAndTgts(const omuPrimTuple& vals);

    modGStepForm* form; // 368, 46
    SAMProcedureForm* sam_form; // 376, 47
    QObjectList commands; // 384
    QObjectList targets; // 408

};

#endif  // #ifdef mmgGDialogMethodImpl_h