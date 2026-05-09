/* -*- mode: c++ -*- */
#ifndef modCClickAndDragMethod_h
#define modCClickAndDragMethod_h

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <mdmCMouseInfo.h>

//
// Forward declarations
//
class modCPositionMethodImpl;
//
// Class definition
//
enum modCViewChangeEnum
{
    modC_VIEW_ENTER,
    modC_VIEW_LEAVE,
    modC_VIEW_NOCHANGE
};


class modCClickAndDragMethod : public modCMethod
{
public:
    modCClickAndDragMethod(
        modCMethodReceiver*,     // the recipient of the data collected
        modCPositionMethodImpl*  // ClickAndDrag will delete this memory.
    );
    ~modCClickAndDragMethod();

    //
    // Standard methods
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    //
    // Method Reciever interface
    //
    virtual void ValueChanged(modCMethod*);
    virtual void Done(modCMethod*);
    virtual void DirectManipulation(
        DirectManipReason,
        modCMethod*
    );

    //
    // Get the value as a string, int, or float.
    //
    int ViewID() { return viewid; };
    modCViewChangeEnum ViewChange() { return viewChange; };

    void MMPoint(double point[2]) {
        point[0] = mmPoint[0];
        point[1] = mmPoint[1];
    };
    void PixPoint(int point[2]) {
        point[0] = pixPoint[0];
        point[1] = pixPoint[1];
    };
    void DeltaMmPoint(double point[2]) {
        point[0] = dmmPoint[0];
        point[1] = dmmPoint[1];
    };
    void DeltaPixPoint(int point[2]) {
        point[0] = dpixPoint[0];
        point[1] = dpixPoint[1];
    };
    int Modifier() const { return modifier; };
    mdmCDragTransitionEnm Transition() const { return transition; };
    int Button() const { return button; }

protected:
    int viewid; // 16, 4
    double mmPoint[2]; // 24, 3; 32, 4
    int pixPoint[2]; // 40, 10; 44, 11
    double dmmPoint[2]; // 48, 6; 56, 7
    int dpixPoint[2]; // 64, 16; 68, 17
    int modifier; // 72, 18
    mdmCDragTransitionEnm transition; // 76, 19
    modCViewChangeEnum viewChange; // 80, 20
    int button; // 84, 21

private:
    modCPositionMethodImpl* methodImpl; // 88, 11
};


#endif  // #ifdef modCClickAndDragMethod_h