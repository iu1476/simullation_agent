/* -*- mode: c++ -*- */
#ifndef modCPickStep_h
#define modCPickStep_h


//
// Begin Local Includes
//

#include <modCStep.h>

#include <g3dPoint.h>
#include <omuPrimTuple.h>
#include <sesCPickGC.h>

//
// Forward Declarations.
//

class modCPickMethod;
class modCStepReceiver;
class modCMethodFactory;
class modCProcedure;

//
// Class definition
//
class modCPickStep : public  modCStep
{
public:

    modCPickStep(int seq);

    modCPickStep(modCProcedure* parent, int sequence = 0);


    virtual ~modCPickStep();


    // Steps interface

    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();
    virtual void Done(modCMethod* pMethod);

    virtual void ValueChanged(modCMethod* pMethod);
    virtual bool MakeNonPickabale(const modCPickStep* other);

    virtual g3dPoint getG3dPoint() const;
    virtual void getPickedNode(omuPrimTuple&) const;
    bool pointWasPicked() const { return b_pointWasPicked; }

    //  Boolean return indicates if data is set.
    virtual bool getPickData(omuPrimTuple&);
    bool setPickData(const omuPrimTuple&);

    const sesCPickGC& PickGC() const { return *pickGC; }
    sesCPickGC& PickGC() { return *pickGC; }

    modCProcedure* getParent() { return parent; }


    // empty pick ok to end step
    void AllowConfirmOnZeroHits(bool tf) { allowConfirmOnZeroHits = tf; }

protected:

    modCPickMethod* m_pickMethod; // 40, 5
    bool             b_pointWasPicked; // 48, 48
    g3dPoint        m_pick; // 52, 13; 56, 14; 60, 15; 64, 16
    // method used to get mouse information
    modCStepReceiver* rcvr;        // 72, 9 rcvr that this step reports to.
    modCProcedure* parent; // 80, 10

    sesCPickGC* pickGC; // 88, 11
    omuPrimTuple pickData; // 96
    bool allowConfirmOnZeroHits; // 256

};

#endif  // #ifdef modCPickStep_h