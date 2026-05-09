/* -*- mode: c++ -*- */
#ifndef skcKPointStep_h
#define skcKPointStep_h

//
// Begin Local Includes
//
#include <gslPoint.h>
#include <gslVector.h>
#include <modCPickStep.h>
#include <skcKSketchModeTypes.h>
#include <cowListString.h>
#include <gruHitList.h>
#include <skcPDO.h>
//
// Forward Declarations
//

class skcSketch;
class modCPickMethod;
class modCScalarMethod;
class modCButtonMethod;
class skcKBaseProcedure;
class modCComboMethod;
//
// Class definition
//

class skcKPointStep : public modCPickStep
{
public:
    ////////////////////////////
    // Constructors, Destructor
    enum MB2Status 
    {
        EnableMB2,
        DisableMB2
    };

    skcKPointStep(
        SketchModeType,          // set which mode
        int _sequence = 0,       // step sequence
        const gslPoint* = 0,    // p1
        const gslPoint* = 0,    // p2
        const skcSketch* = 0,   // the sketch
        const gslVector* = 0,   // a vector
        MB2Status = EnableMB2    // allow step termination on MB2?
    );

    // for splines
    skcKPointStep(
        int _sequence,           // step sequence
        const gslArrayPoint&,   // point array
        const skcSketch*,       // the sketch
        MB2Status = EnableMB2    // allow step termination on MB2?
    );

    skcKPointStep(const skcKPointStep&);
    ~skcKPointStep();

    // Required interface steps must support.
    //
    virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Receiver interface
    //
    // Done is a required interface. must be implemented others are optional
    virtual void Done(modCMethod*);

    //  Methods that handle mouse motion
    virtual void ValueChanged(modCMethod*);
    virtual void DirectManipulation(
        DirectManipReason,	     // Reason the DirectManip method is called
        modCMethod*	             // which method
    );
    ///callback
    skcKBaseProcedure* GetProcedure() { return procedure; }
    void SetProcedure(skcKBaseProcedure* proc) { procedure = proc; }
    //
    // GetValue interface. This is how procedures retrieve the value
    //
    // return false if any point/vector not changed
    bool GetValue(gslPoint&);
    bool GetValue(gslPoint&, gslPoint&);
    bool GetValue(gslVector&);

    int GetOwnerGeomId()const;
    const skcHitRecord& GetSelection(int i)const;
    bool& AllowEndModeOnMB2() { return allowEndModeOnMb2; }
    void SetCustomOptionsList(const cowListString& list);
    void UpdateOptionMethod(const modCMethodFactory* factory);

    // return pick as (x,y) for custom picks
    virtual bool getPickData(omuPrimTuple&);

    bool InterestingLinesAreDisplayed()
    {
        return interestingLinesAreDisplayed;
    }
    void SetInterestingLinesAreDisplayed(bool tf)
    {
        interestingLinesAreDisplayed = tf;
    }

private:

    gruHitList& HitList() { return hitList; }

    // state indicators

    SketchModeType mode; // 264, 66
    const skcSketch* sketch; // 272, 34

    // local storage for rubberbanding information - mode dependent
    gslPoint point1;    // 280 1st point 
    gslPoint point2;    // 320 2nd point
    gslArrayPoint points;    // 360 spline points
    gslVector vector1;   // 408 a vector
    modCScalarMethod* keyinMethod;   // // 440, 55 method to key-in points
    int p1Entered; // 448, 112
    int p2Entered; // 452, 113
    int v1Entered; // 456, 114
    MB2Status mb2allow; // 460, 115
    bool allowEndModeOnMb2; // 464
    bool value1Changed; // 465
    bool value2Changed; // 466

    modCButtonMethod* choiceMethod; // 472, 59 spline Done button
    cowListString buttons; // 480, 120 resource string for done button
    skcKBaseProcedure* procedure; // 512, 64 call back to procedure on mouse movement

    modCComboMethod* optionMethod; // 520, 65 optional choice method
    bool bCustomOptionMenu; // 528 for the custom combo box
    cowListString selectionOpts; // 536, 134 for the customised option list.

    gruHitList hitList; // 568
    skcHitRecordArray selectionsInStep; // 616
    skcHitRecord comp; // 648, 81
    bool interestingLinesAreDisplayed; // 704 flag to find if temp construction
    // lines are added to sketch
};

#endif  // #ifdef skcKPointStep_h