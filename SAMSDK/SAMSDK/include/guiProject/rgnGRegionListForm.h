/* -*- mode: c++ -*- */
#ifndef rgnGRegionListForm_h
#define rgnGRegionListForm_h

//
// Begin local includes 
//
#include <cowListInt.h>
#include <cowListString.h>
#include <SAMProcedureForm.h>

// Forward declarations

class rgnGRegionListDB;
class SAMDialog;
class omuPrimTuple;
// Class definition
class rgnGRegionListForm : public SAMProcedureForm
{
    Q_OBJECT
public:
    // Constructors and destructor
    rgnGRegionListForm(SAMGuiObjectManager* owner);
    ~rgnGRegionListForm();

    // Virtual methods
    virtual void Reset(const omuPrimTuple&);

    void packageUserData(const QString&);
    void packageUserDataForApply(const QString&);
    // Interface to return values passed from the ker, removes the need
    // for the dialog to be a friend of the form.
    omuPrimTuple InitValues() const { return initValues; }

    void HighlightRegion(const cowListInt&, const cowListString&);

private:

    // Copy constructor and operators with no definitions:
    rgnGRegionListForm(const rgnGRegionListForm&);
    rgnGRegionListForm& operator=(const rgnGRegionListForm&);

    // Methods for mode initialization actions:
    void activate();
    void deactivate();


    // Call-back for updating sets when the user modifies them 
    static void PartSetsCB(void*, bool);
    static void AssySetsCB(void*, bool);
    static void SurfaceCB(void*, bool);

    // Methods for creating the associated dialog box:

    // dialog data member
    rgnGRegionListDB* db; // 424, 53 Dialog associated with this form
    omuPrimTuple initValues; // 432 Data passed from the ker
    cowListInt selectedRegionTypes; // 592 Data to pass to the
    // ker for highlighting
    cowListString selectedRegionNames; // 624 Pass to ker for highlighting
    bool partSets; // 656
    bool assySets; // 657
protected:
    /// Returns the first dialog to be posted.
    virtual SAMDialog* getFirstDialog();
};

#endif  // #ifdef rgnGRegionListForm_h