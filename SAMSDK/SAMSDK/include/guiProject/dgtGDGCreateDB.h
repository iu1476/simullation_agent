/* -*- mode: c++ -*- */
#ifndef dgtGDGCreateDB_h
#define dgtGDGCreateDB_h

// Begin local includes
#include <SAMDataDialog.h>
#include <cmdGCommandDoneCB.h>

class dgtGDGCreateForm;
class dgtGDGBaseCreate;
class dgtGDisplayGrpCreateTipDB;
class QPushButton;
class dgtGDGUndoRedoProxy;

class dgtGDGCreateDB : public SAMDataDialog
{
    Q_OBJECT
public:
    /// Constructor.
    dgtGDGCreateDB(
        dgtGDGCreateForm* form,
        const QString &title
    );

    ~dgtGDGCreateDB();

    dgtGDGCreateForm* myForm() { return mform; }

public:
    int onCmdDismiss();

public:
    QString LeafCommand();

    void SetDoubleClick( bool flag ) { allowDoubleClick = flag; }

    void show();

    void replace();
    void remove();
    void undo();
    void redo();

protected:
    // Members
    dgtGDGCreateForm* mform; // 416, 52

    // Widgets
    dgtGDGBaseCreate* dgStuff; // 424, 53
    dgtGDisplayGrpCreateTipDB* createTipDB; // 432, 54

private:
    void sendBooleanCommand_undoredo(const char* operation);
    void sendBooleanCommand( const char *operation );
    
    static void undoCB( void *data, bool val );

    bool allowDoubleClick;
    QPushButton* undoBtn;
    QPushButton* redoBtn;
    dgtGDGUndoRedoProxy* undoProxy;

};

#endif  // #ifdef dgtGDGCreateDBh
