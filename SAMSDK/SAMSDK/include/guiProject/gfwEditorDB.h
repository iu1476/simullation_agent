/* -*- mode: c++ -*- */
#ifndef gfwEditorDB_h
#define gfwEditorDB_h



//
// Includes
//

// Begin local includes
#include <SQTGAPI.h>
#include <SAMDataDialog.h>
#include <QString>

//
// Forward declarations
//

class SAMForm;
class QString;

//
// Class definition
//

class SQTGAPI gfwEditorDB : public SAMDataDialog
{
    Q_OBJECT
public:

    // Constructor and destructor:
    gfwEditorDB(SAMForm*,
        const QString& editorDBname,
        bool createDefaultActions = true,
        uint opts = DIALOG_NORMAL,
        uint nonDefaultActions = 0);
    ~gfwEditorDB();


    //Pure virtual functions
    virtual void SetDefaultState(const QString& name) = 0;
    virtual void RetrieveEO(const QString& name) = 0;
    virtual QString CommandString() = 0;

    //Interface to check data validity
    virtual bool CheckValid();

    //Interface to data members
    void SetForm(SAMForm* mnger);

    virtual bool AreDataChanged() const;


protected:

    void SetIsNewEntry(bool newEntry);
    bool GetIsNewEntry();
    bool bailout();

    //Data members
    QString currentItemName; // 416, 52; 424, 53


private:
    bool isNewEntry; // 432

};


#endif