/* -*- mode: c++ -*- */
#ifndef modGForm_h
#define modGForm_h


//
// Forward declarations
//
class SAMDialog;
class modGModeFactory;
class modGModeMessenger;

//
// Begin local includes 
//
#include <QString>
#include <modGMode.h>
//
// Class definition
//

class modGForm : public modGMode
{
    friend class modGFormStack;

    // bailout continue callback procedure
    // client data
    typedef void (*CBProc)(void*);

public:
    //
    // cancel callback type
    //
    typedef void (*dbCancelProcType) (void*);//   client data

    // Constructors, Destructor
    // 
    // indicates one instance of dialog box
    modGForm(int = 1, bool useNewApi = false);

    ~modGForm();

    // 
    // install version for step forms used in dialog step of procedures
    // 
    // install the form
    void install();

    // 
    // install version for form modes.  checks to make sure form not already
    // installed.  If it is and data has changed a dialog will be posted
    // to check if data should be saved.  Once the dialog buttons are processed
    // the callback supplied will be called.
    // 
    virtual bool install(CBProc, void*);

    void Abort();		   // cancel mode w/out calling bailout.

    void continueInstallation();

    // form specific methods
    void popDownDialog();
    void popUpDialog(int repopulate = 1);

    void startPopup();

    static void switchModule(modGModeFactory&);

    //  Methods needed for cancel/bailout processing
    //  Bailout in the base class will return a 1 which indicates it
    //  is ok to cancel.  Bailout -if needed in derived classes - should
    //  check for modified data.  If no data will be lost then bailout should
    //  return a 1 indicating it is ok to cancel.  If data will be lost...
    //  bailout should return a 0.  The base classes will post a warning dialog
    //  - when needed - based on the return value of bailout.  

    SAMDialog* myDialog() { return getDialog(); }      // return pointer to form's dialog 

    bool bailoutCalled;            // flag set when bailout is called

    // cancel method set  so if cancel activated either
    // in the form or by closing the window or from the prompt area cancel
    // will cancel the mode through the mode installer after any bailout 
    // processing.  This is set by the dialog method impl for forms used in
    // procedures and by the installer for forms installed through installer  

    void setDbCancelProc(dbCancelProcType, void*);
    void unSetDbCancelProc();

    int  cancel();		   // cancel the form through CB

    // cancel hook
    virtual void AbortHook();

    //  virtual method which can be used when mode factory destroys forms
    virtual void DestroyForm();

    void  SetModeName(const QString& _mn) { modeName = _mn; };
    const QString& GetModeName() const { return modeName; };


    //  method to check if auxDialog with specific title string is  created
    //  if yes,  pop it up
    bool AuxDialogCheck(const QString& titleName);

    /// Method indicating if dialog should cancel during context changes.
    /// Defualt implementation is to cancel forms during context changes.
    virtual bool okToCancel();

protected:
    //  pure virtual methods for management of the associated dialog box 
    virtual void populateDialog(SAMDialog* = 0);
    virtual SAMDialog* createDialog();
    void commitContinued();          //virtual from mode used in procedures

    //  Data Members
    bool               usingNewApi; // 40
    QString            modeName;       // 48, 6; 56, 7 name of form set by mode factory
    bool               onlyOneDialog;  // 64 flag showing if only one db instance
    bool               haveToLower;    // 65 shows if dialog had to be popped down
    int                numAuxDialogs;  // 68, 17 number of secondary db instances 

    SAMDialog** auxSAMDialogs;     // 72, 9 an array of secondary instances
    SAMDialog* samDialogToPopUp;  // 80, 10 top dialog
    SAMDialog* samDialog;       // 88, 11 dialog ptr for which queries are issued
    virtual SAMDialog* getDialog();
    bool* auxLower;       // 96, 12 aux dialog had to be popped down?

    dbCancelProcType     cancelProc;   // 104, 13 cancel cb provided
    void* cancelData;   // 112, 14 client data

    void deinstall();		     // Un install the mode

    //  save callback data supplied on install
    CBProc continueBailoutProc;	// 120, 15 cb executed on yes/no save changes button

    void* procData; // 128, 16 this pointer supplied on install

private:
    
    int numCallbacksAdded; // 136, 34

    //  Copy constructor and operators not provided
    modGForm(const modGForm&);
    modGForm& operator=(const modGForm&);

    // CB to handle bailout button actions 
    static void BailoutCB(void*, void*);
};

#endif  // #ifdef modGForm_h