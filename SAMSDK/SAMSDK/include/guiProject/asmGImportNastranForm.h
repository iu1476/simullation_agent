/* -*- mode: c++ -*- */
#ifndef asmGImportNastranForm_h
#define asmGImportNastranForm_h

// Begin local includes 
#include <modGQCStepForm.h>
#include <omuPrimTuple.h>

// Forward declarations
class modGQCDialog;
class asmGImportNastranDB; 

class asmGImportNastranForm : public modGQCStepForm
{
   Q_OBJECT
public:
    asmGImportNastranForm(SAMGuiObjectManager *owner);
    ~asmGImportNastranForm();

    void Reset(const omuPrimTuple&);
    void packageUserData(const QString&);

protected:
    SAMDialog *getFirstDialog();

private:
    // Copy constructor and operators with no definitions:
    asmGImportNastranForm(const asmGImportNastranForm &);
    asmGImportNastranForm &operator=(const asmGImportNastranForm &);

    asmGImportNastranDB *m_importDB;
    omuPrimTuple m_initValues;
};

#endif
