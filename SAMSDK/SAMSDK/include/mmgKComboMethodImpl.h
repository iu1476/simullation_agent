/* -*- mode: c++ -*- */
#ifndef mmgKComboMethodImpl_h
#define mmgKComboMethodImpl_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCComboMethodImpl.h>

//
// Forward Declarations
//
class modCStrategy;
//
// Class definition
//

class mmgKComboMethodImpl : public modCComboMethodImpl
{
public:
    // Constructors, Destructor
    mmgKComboMethodImpl(
        modCStrategy* strategy,
        const QString& methodName,
        const cowListString&,
        int def,
        const QString& widgetAlias,
        int comboSize,
        bool setComboSize
    );

    virtual ~mmgKComboMethodImpl();

    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const modCStepStateInfo*);
    virtual void ExternalValueChanged(const modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

    // reset the user data of an executing dialog step
    virtual void ResetData(const cowListString& resetVal, int choice);


protected:
    modCStrategy* strategy; // 104, 13
    QString methodName; // 112, 14; 120, 15

};

#endif  // #ifdef mmgKComboMethodImpl_h