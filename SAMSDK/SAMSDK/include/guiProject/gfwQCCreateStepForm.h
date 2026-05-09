/* -*- mode: c++ -*- */
#ifndef gfwQCCreateStepForm_h
#define gfwQCCreateStepForm_h


// Begin local includes 

#include <SQTGAPI.h>
#include <SAMProcedureForm.h>
#include <QString>
#include <QString>
#include <omuPrimTuple.h>

// Forward declarations

class SAMStringTarget;
class gfwCreateDB;
class gfwRepository;


// Class definition

class SQTGAPI gfwQCCreateStepForm : public SAMProcedureForm
{
    Q_OBJECT
public:
    gfwQCCreateStepForm(
        SAMGuiObjectManager* owner,     ///< Owner of this form.
        gfwRepository* repo,           ///< Object repository.
        const QString& title = QString()      ///< Create dialog title.
    );

    ~gfwQCCreateStepForm();

private:
    gfwQCCreateStepForm(const gfwQCCreateStepForm&);
    gfwQCCreateStepForm& operator=(const gfwQCCreateStepForm&);

public:

    // Derived class should always redefine this method for their custom needs.
    virtual SAMDialog* getFirstDialog();

    virtual void Reset(const omuPrimTuple& initVals);

    omuPrimTuple InitValues() const { return initValues; }

    virtual void packageUserData(const QString& cmd);

    virtual bool doCustomChecks();

protected:

    gfwRepository* repository; // 424, 53
    omuPrimTuple initValues; // 432
    SAMStringTarget* nameTgt; // 592, 74
    QString dialogTitle; // 600, 75; 608, 76

private:
    // only valid for objects instantiated from
    // this class.  It is not valid and is 0
    // for objects of forms derived from this
    // class.
    // A derived class should have its own data
    // member for its associated create dialog
    // object.  The class is responsible to
    // construct and delete that dialog object
    // itself.
    gfwCreateDB* privateCreateDB; // 616, 77
};


#endif  // #ifdef gfwQCCreateStepForm_h