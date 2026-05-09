/* -*- Mode: C++ -*- */
#ifndef gfwEditorForm_h
#define gfwEditorForm_h

// Begin local includes

#include <SAMCreateEditForm.h>
#include <gfwEditorDB.h> 

class gfwRepository;

class SQTGAPI gfwEditorForm : public SAMCreateEditForm
{
    Q_OBJECT

public:
    // Constructor and destructors:

    // Use this constructor for EDIT
    gfwEditorForm(
        SAMGuiObjectManager* owner       ///< Owner (a module or a toolset) of the form.
    );
    // Use this constructor for CREATE
    gfwEditorForm(
        SAMGuiObjectManager* owner,      ///< Owner (a module or a toolset) of the form.
        gfwRepository* repo             ///< Provides services such as getDefaultString
    );
    ~gfwEditorForm();

public slots:
    int onCmdActivate(QObject* sender, uint sel, void* ptr);
public:

    // interface
    SAMDialog* getFirstDialog() = 0;

    QString getCommandString();
    bool doCustomChecks();
    bool okToCancel();

    gfwRepository* repo;
};

#endif 