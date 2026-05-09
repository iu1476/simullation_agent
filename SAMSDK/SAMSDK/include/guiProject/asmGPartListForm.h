/* -*- mode: c++ -*- */
#ifndef asmGPartListForm_h
#define asmGPartListForm_h

//
// Begin local includes 
//
#include <modGQCStepForm.h>

//
// Forward declarations
//

class asmGPartListDB;
class SAMDialog;
class omuPrimTuple;
// Class definition
class asmGPartListForm : public modGQCStepForm
{
    Q_OBJECT
public:
    // Constructors and destructor
    asmGPartListForm(SAMGuiObjectManager *owner);
    ~asmGPartListForm();

    virtual void Reset(const omuPrimTuple&);

    void packageUserData(const QString& cmd);

    void packageUserDataForApply(const QString& cmd);

    omuPrimTuple InitValues() const { return initValues; }

    void PreviewInstances();

    void SetLightweight(bool tf){lightweight = tf;}

private:
    // Copy constructor and operators with no definitions:
    asmGPartListForm( const asmGPartListForm & );
    asmGPartListForm & operator=( const asmGPartListForm & );
    // Methods for creating the associated dialog box:

    // dialog data member
    asmGPartListDB* db; // 424, 53
    omuPrimTuple initValues; // 432 dialog box initial data
    int numValues; // 592, 148
    bool lightweight; // 596
    
protected:

    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef asmGPartListForm_h
