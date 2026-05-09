/* -*- mode: c++ -*- */
#ifndef mmgKDialogMethodImpl_h
#define mmgKDialogMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCDialogMethodImpl.h>
#include <QString>

//
// Forward Declarations
//
class modCStrategy;

//
// Class definition
//

class mmgKDialogMethodImpl : public modCDialogMethodImpl
{
public:
    // Constructors, Destructor
    mmgKDialogMethodImpl(
        const QString& _dbName,
        const omuPrimTuple& _init,  // dialog box initial values
        modCStrategy* strategy,
        const QString& methodName
    );

    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();
    // reset the user data of an executing dialog step
    virtual void ResetData(const omuPrimTuple& resetVal);

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(
        const  mdmCMouseInfo*
    );

protected:
    modCStrategy* strategy; // 360, 45
    QString methodName; // 368, 46; 376, 47

};

#endif  // #ifdef mmgKDialogMethodImpl_h