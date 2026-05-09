/* -*- mode: c++ -*- */
#ifndef mmgKPositionMethodImpl_h
#define mmgKPositionMethodImpl_h


//
// Begin Local Includes
//
#include <QString>
#include <modCPositionMethodImpl.h>
//
// Forward Declarations
//
class modCStrategy;


//
// Class definitions
//

class mmgKPositionMethodImpl : public modCPositionMethodImpl
{
public:
    // Constructors, Destructor

    mmgKPositionMethodImpl(
        modCStrategy* strategy,
        const QString& methodName
    );

    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // External interface to the method implementation.
    //
    virtual void ExternalDone(const  modCStepStateInfo*);
    virtual void ExternalValueChanged(const  modCStepStateInfo*);
    virtual void ExternalDirectManipulation(
        const mdmCMouseInfo*
    );

    // Replaces the rubber band information with the given information.
    virtual void ResetRubberBand(const mdmCRubberBandInfo* rubberBand);

protected:
    modCStrategy* m_strategy; // 136, 17
    QString m_methodName; // 144, 18; 152, 19
    bool m_isSuspended; // 160
};


#endif  // #ifdef mmgKPositionMethodImpl_h