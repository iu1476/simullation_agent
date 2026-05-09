/* -*- mode: c++ -*- */
#ifndef ftsGFeatListForm_h
#define ftsGFeatListForm_h

// Begin local includes
#include <modGQCStepForm.h>
#include <cowListInt.h>

// Forward declarations
class ftsGFeatListDB;
class modGQCDialog;

// Class definition
class ftsGFeatListForm : public modGQCStepForm
{
    Q_OBJECT
public:
    // Constructors and destructor
    ftsGFeatListForm(SAMGuiObjectManager* owner);
    ~ftsGFeatListForm();

    //  derived form must redefine packageUserData.  It will set up the object
    //  array from the widget data and call the done proc that is supplied
    //  by the dialog method impl.
    void packageUserData(const QString&);

    // Redefine 'apply' too.
    virtual void packageUserDataForApply(const QString&);

    void HighlightFeatures(const cowListInt& feat_ids);

    //  Method for reset of dialog box with initial values
    void Reset(const omuPrimTuple&);
    omuPrimTuple InitValues() const { return initValues; }

private:
    // Copy constructor and operators with no definitions:
    ftsGFeatListForm(const ftsGFeatListForm&);
    ftsGFeatListForm& operator=(const ftsGFeatListForm&);
    // Methods for mode initialization actions:
    // Methods for creating the associated dialog box:

    // dialog data member
    ftsGFeatListDB* db; // 424, 53
    omuPrimTuple initValues; // 
    int numValues;
    cowListInt feat_ids_to_hl;
    bool highlight_children;
protected:
    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef ftsGFeatListForm_h