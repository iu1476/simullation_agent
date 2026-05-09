/* -*- mode: c++ -*- */
#ifndef modGStepForm_h
#define modGStepForm_h

//
// Forward declarations
//

//
// Begin local includes 
//
#include <modGForm.h>
#include <modCDialogMethodImpl.h>

class omuPrimTuple;

//
// Class definition
//

class modGStepForm : public modGForm
{
public:
    //
    // done callback type
    //
    typedef void (modCDialogMethodImpl::* dbDoneTuple) (const omuPrimTuple&);
    //
    // backup callback type 
    //   - a static method with a single void * argument for the this ptr
    // 
    typedef void (*dbBackupProcType) (void*);//   client data
                                             
    // Constructors, Destructor
    modGStepForm(
        int = 1,                    // indicates one instance of dialog box
        bool useNewApi = false
    );

    virtual ~modGStepForm();

    // done method set by DialogMethodImpl.  It is called by derived form's
    // apply method so that the data from the dialog form can be passed
    // back to the method impl which in turn can pass it back to the step
    void setDbDoneProc(dbDoneTuple, modCDialogMethodImpl*);
    void unSetDbDoneProc();

    void setDbValueChangedProc(dbDoneTuple, modCDialogMethodImpl*);
    void unSetDbValueChangedProc();

    // backup procedure set by DialogMethodImpl when backup is enabled.
    // It is set to the same cb procedure as the black arrow button in the
    // prompt area and allows the user to backup the procedure by either
    // pushing the black arrow in the prompt line or the backup button in
    // the dialog box.  
    // The form's dialog should define a BACKUP btn whose cb action calls the
    // form's backup method.  

    void setDbBackupProc(dbBackupProcType, void*);
    void unSetDbBackupProc();

    virtual void Reset(const omuPrimTuple&) = 0;

    virtual void backupMethod();

    virtual bool clearPrompt();

protected:
    //  Data Members
    dbDoneTuple doneTuple;        // 144, 18 done cb called by derived forms
    modCDialogMethodImpl* mthd;      // 168, 21 dialog method impl used to call cb
    dbDoneTuple valueChangedTuple;// done cb called by derived forms
    modCDialogMethodImpl* vcmthd;    // dialog method impl used to call cb
    dbBackupProcType backupProc;  // backup cb provided
    void* backupData;  // backup client data

private:
    //  Copy constructor and operators not provided
    modGStepForm(const modGStepForm&);
    modGStepForm& operator=(const modGStepForm&);
    int operator == (const modGStepForm&)const;
    int operator != (const modGStepForm&)const;
};

#endif  // #ifdef modGStepForm_h