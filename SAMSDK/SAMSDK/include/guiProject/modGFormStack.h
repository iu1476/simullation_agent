/* -*- mode: c++ -*- */
#ifndef modGFormStack_h
#define modGFormStack_h

//
// Forward Declarations
//

class modGFormStack;
class modGForm;
class modGMode;
class modGModeFactory;
class modGStepForm;

//
// Includes
//


// Begin local includes 
#include <QObject>

//
// typedefs
// signature of static method supplied for cancel confirmation
//
typedef void (*cancelCBProc)(	// callback procedure
    void*,		// client data - client's this ptr
    bool		// flag indicating id dict valid
    );

class modGFormStack : public QObject
{
    Q_OBJECT
    friend class modGForm;

public slots:

    void onCmdSaveChanges();

public:

    static void Finalize();        // delete *the* instance    

    static modGFormStack* Instance();  // return *the* instance

    void CancelAllForms(
        cancelCBProc,    // client cancel notification method
        void*		// client this ptr data
    );

    //  Method to set stepform ptr.  Set by dialog impl on execute/resume
    //  reset to 0 on cancel or suspend.  Stack needs to know if a procedure
    //  form is active so it can be skipped when checking forms during cancel

    void SetForm(modGStepForm* frm) { procForm = frm; }
private:

    //  constructor/destructor

    modGFormStack();

    ~modGFormStack();

    // form manipulation methods

    void add(modGMode*);

    // 1:remove o.k.    0:entry not found
    int remove(modGMode*);

    void switchModule(modGModeFactory&);

    // explicitly not provided
    modGFormStack(const modGFormStack&);                             

    // explicitly not provided
    modGFormStack& operator= (const modGFormStack&);                             

    struct formStackNode
    {
        modGForm* frm; // 0, 0
        formStackNode* next; // 8, 1
        formStackNode* prev; // 16, 2
    };
private:

    cancelCBProc  cbProc; // 8, 1
    void* clientData; // 16, 2
    modGForm* currForm; // 24, 3
    modGStepForm* procForm;    // 32, 4 ptr set during procedure's dialog step

    int numForms; // 40, 10

    formStackNode* top; // 48, 6
    formStackNode* bottom; // 54, 7

    bool switching; // 64

    // private utility method to find the node that contains specific MO

    //mo to be found returns ptr to node with mo 
    formStackNode* Find(modGForm* ) const;
};

#endif /*modGFormStack_h*/