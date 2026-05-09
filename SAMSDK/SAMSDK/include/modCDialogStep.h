/* -*- mode: c++ -*- */
#ifndef modCDialogStep_h
#define modCDialogStep_h

//
// Begin Local Includes
//
#include <QString>
#include <QObjectList>
#include <modCStep.h>
#include <omuPrimTuple.h>

//
// Forward Declarations.
//
class modCMethodFactory;
class modCDialogMethod;
class modCTreeMethod;
//
// Class definition
//

class modCDialogStep : public modCStep
{
public:
    modCDialogStep(
        const QString&,
        const omuPrimTuple&,
        int _sequence = 0
    );
    modCDialogStep(
        const QString&,
        int _sequence = 0
    );
    virtual ~modCDialogStep();

    // Member functions
    //
    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Receiver interface
    //
    // Done is a required interface. must be implemented
    virtual void Done(modCMethod*);
    virtual void ValueChanged(modCMethod*);

    void setTreePatterns(const cowListString& patterns);
    void setTreeAlias(const QString& alias);

    void setCommandsAndTargets(QObjectList* cmds, QObjectList* tgts = 0);

    //
    // Method to be used by procedure to get data as array of object pointers
    //
    const omuPrimTuple& GetData() const { return values; }

    // Set init values (used by select region step)
    void SetInitValues(const  omuPrimTuple& initVal)
    {
        values = initVal; initValues = initVal;
    }

    // reset the user data of an executing dialog step
    void ResetData(const omuPrimTuple& resetVal);

    // Method to reset the form name after the step has been
    // constructed
    void ResetFormName(const QString& formName) { dbName = formName; }

protected:
    void unPackageValues(const  omuPrimTuple& vals);

    modCDialogMethod* method; // 40, 5
    modCTreeMethod* treeMethod; // 48, 6

private:
    QString dbName;        // 56, 7; 64, 8 dialog box name (form name actually)
    omuPrimTuple values;        // 72 dialog box data
    omuPrimTuple initValues;    // 232 dialog box initial data
    QObjectList* cmdList;       // 392, 49 List of command keywords manipulated by dialog
    QObjectList* tgtList;       // 400, 50 List of non command processing targets 
    cowListString treePatterns;  // 408 List of patterns to listen to from the tree
    QString treeAlias; // 440, 55; 448, 56 Alias for the tree
};
#endif  // #ifdef modCDialogStep_h
