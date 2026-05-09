/* -*- mode: c++ -*- */
#ifndef ubiModelCopyForm_h
#define ubiModelCopyForm_h


// Begin local includes

#include <SAMCreateEditForm.h>
#include <SAMStringKeyword.h>


// Forward declarations

class SAMGuiObjectManager;
class SAMGuiCommand;
class SAMBoolKeyword;
class SAMFloatKeyword;
class SAMIntKeyword;
class SAMTogglableKeyword;
class SAMSymConstKeyword;
class ubiModelRepository;
class ubiCopyObjectsDB;


class ubiModelCopyForm : public SAMForm
{
    Q_OBJECT

public:
    friend class ubiModelEditorDB;

public:

    /// Constructor.
    ubiModelCopyForm(
        SAMGuiObjectManager* owner,  // Owner widget
        ubiModelRepository* repo   // Will ask for naming services

    );

    /// Destructor.
    ~ubiModelCopyForm();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiModelCopyForm(const ubiModelCopyForm&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiModelCopyForm& operator=(const ubiModelCopyForm&);

   

protected:
    SAMDialog* getFirstDialog();
    ubiCopyObjectsDB* copyObjectsdb;
    ubiModelRepository* modelRepo; // 392, 49
};


#endif