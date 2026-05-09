/* -*- mode: c++ -*- */
#ifndef rgnGSurfaceCreateForm_h
#define rgnGSurfaceCreateForm_h
// File Name: rgnGSurfaceCreateForm.h
//
// Includes
//

// Begin local includes 
#include <SAMProcedureForm.h>
#include <gfwRepository.h>

//
// Forward declarations
//
class rgnGSurfaceEditorDB;
class rgnGSurfaceCreateDB;
//
// Class definition
//

class rgnGSurfaceCreateForm : public SAMProcedureForm
{
    Q_OBJECT
private:
    // Friend class:
    friend class rgnGSurfaceCreateDB;

public:
    // Constructor and destructor:
    rgnGSurfaceCreateForm(SAMGuiObjectManager* owner, gfwRepository*);
    ~rgnGSurfaceCreateForm();

    virtual void Reset(const omuPrimTuple&);
    int SurfType();

private:

    // Copy constructor and operators with no definitions:

    rgnGSurfaceCreateForm(const rgnGSurfaceCreateForm&);
    rgnGSurfaceCreateForm& operator=(const rgnGSurfaceCreateForm&);

private:
    //  derived form must redefine packageUserData.  It will set up the object 
    //  array from the widget data and call the done proc that is supplied
    //  by the dialog method impl.
    // apply method expects a command argument
    // and will use the command role to
    // issue the command
    void packageUserData(const QString&);

    // Method used to create the first dialog box
    // In the creation process.
    SAMDialog* getFirstDialog();


    // member:
    // This DB is owned by this Form and should
    // be deleted when the form is deleted
    rgnGSurfaceCreateDB* newNameDB; // 424, 53


    omuPrimTuple initValues;    // 432 dialog box initial data
    // Also include in this class any data that is necessary to pass from
    // the NameDB to the EditDB

    static void installCB(void*, void*, omuPrimitive*&);
    static void terminateCB(void*, void*);
    gfwRepository* repositoryState; // 592, 74
};

#endif  // #ifdef rgnGSurfaceCreateForm_h