/* -*- mode: c++ -*- */
#ifndef mmgGPositionMethodImpl_h
#define mmgGPositionMethodImpl_h
//
// Begin Local Includes
//
#include <modCPositionMethodImpl.h>
#include <mdmGManipulatorEventHandler.h>

//
// Forward declare
//
class modCMethodReceiver;
class mdmGManipulator;
class modCStepStateInfo;
class mmgGPositionMethodImpl;

//
// Constants
//

//
// Class definitions
//

class mmgGPositionMethodImplEH : public mdmGManipulatorEventHandler
{
public:

    mmgGPositionMethodImplEH(mmgGPositionMethodImpl& client)
        : mdmGManipulatorEventHandler(), m_client(client) {}

    ~mmgGPositionMethodImplEH();

    // Methods for handling various types of mouse events.  Each method returns
    // true if the event is handled and should not be passed to the next event
    // handler.
    virtual bool HandleClickEvent(const mdmCMouseInfo&);
    virtual bool HandleCrossingEvent(const mdmCCrossingInfo&);
    virtual bool HandleDragEvent(const mdmCMouseInfo&);
    virtual bool HandleMotionEvent(const mdmCMouseInfo&);

private:

    mmgGPositionMethodImpl& m_client;
};


class mmgGPositionMethodImpl : public modCPositionMethodImpl
{
    friend class mmgGPositionMethodImplEH;

public:

    enum PositionTarget 
    {
        ON_VIEWPORT,
        ON_VIEWMANIP
    };

    // Constructors, Destructor
    mmgGPositionMethodImpl(PositionTarget);
    ~mmgGPositionMethodImpl();

    //
    // From the modCMethod base class these are for the
    // transistion in the method.
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Methods called to change the state externally. ie from
    //
    virtual void ExternalDone(const  modCStepStateInfo*);
    virtual void ExternalValueChanged(const  modCStepStateInfo*);
    virtual void ExternalDirectManipulation(const mdmCMouseInfo*);

private:
    mdmGManipulator* manipulator; // 136, 17
    bool                 isSuspended; // 144
    bool                 resentMB2; // 145
    mmgGPositionMethodImplEH* m_eventHandler; // 152, 19

    //
    // Methods for manipulator actions
    //
    virtual void ClickAction(const mdmCMouseInfo&);
    virtual void MotionAction(const mdmCMouseInfo&);
    virtual void CrossingAction(const mdmCCrossingInfo&);

    //
    // Done action
    //
    static void DoneProc(void*, void*);
};

#endif  // #ifdef mmgGPositionMethodImpl_h
