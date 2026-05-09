/* -*- mode: c++ -*- */
#ifndef modCPickMethod_h
#define modCPickMethod_h


//
// Begin Local Includes
//
#include <g3dPoint.h>
#include <modCMethod.h>
#include <mdmCMouseInfo.h>
#include <sesCPickGC.h>
//
// Forward declarations
//
class modCMethodReceiver;
class modCPositionMethodImpl;
class modCButtonMethod;
class modCMethodFactory;
//
// Class definition
//

class modCPickMethod : public modCMethod
{
public:
    modCPickMethod(
        modCMethodReceiver*,     // the recipient of the data collected
        modCPositionMethodImpl*, // ClickAndDrag will delete this memory.
        modCMethodFactory*       // factory used to create the choice
                       // method for the disambiguate gui.
    );
    ~modCPickMethod();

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
    // Specific interface to get the value of the method
    //
    enum ActionEnm 
    {
        SELECT,			// replace SOL with the selection
        APPEND,			// Append to SOL with selection
        REMOVE,			// Remove selected objects from SOL
        CYCLE_FORWARD,		// cycle through SOL forward
        CYCLE_BACKWARD,		// cycle through SOL backward
        CYCLE_DONE              // ok button in the cycling gui was pressed
    };

    void Disambiguate(); // Display the diambiguation GUI
    void DisplayPolygonPrompt(); // Display the polygon GUI
    void CancelPolygonPrompt(); // Cancel the polygon GUI

    sesCPickApertureTypeEnum GetApertureType() const 
    {
        return apertureType;
    }

    const g3dPoint& GetPosition() const 
    {
        return point;
    }

    double GetApertureSize() const 
    {
        return aperture;
    }

    void GetPickRectangle(g3dPoint _aper[2]) const 
    {
        _aper[0] = pickAperture[0];
        _aper[1] = pickAperture[1];
    }

    g3dListPoint GetPickPolygon() const {
        return pickPolygon;
    }

    ActionEnm GetAction() const {
        return action;
    };

    mdmCCrossingDirectionEnm ViewChange() const { return viewChange; }
    int Modifier() const { return modifier; };
    mdmCDragTransitionEnm Transition() const { return transition; };
    int Button() const { return button; }

    // Allow the step to receive a ValueChange for MB3 clicks.
    void SetClickMB3(bool val) { clickMB3 = val; }
    bool ClickMB3() const { return clickMB3; }

protected:
    //
    // Data members for the method.
    //

private:
    modCPositionMethodImpl* methodImpl; // 16, 2
    modCButtonMethod* disambiguateMethod; // 24, 3
    modCButtonMethod* polygonMethod; // 32, 4
    modCMethodFactory* methodFactory; // 40, 5


    // Results of the pick
    ActionEnm action;   // either click or dragType. // 48, 12
    sesCPickApertureTypeEnum apertureType; // 52, 13
    g3dPoint point; // 56, 14; 60, 15; 64, 16; 68, 17
    double aperture; // 72, 9
    g3dPoint pickAperture[2]; // 80, 
    g3dListPoint pickPolygon; // 112
    bool needPolygonPrompt; // 144, 144

    mdmCCrossingDirectionEnm viewChange; // 148, 37
    int modifier; // 152, 38
    mdmCDragTransitionEnm transition; // 156, 39
    int button; // 160, 40
    bool clickMB3; // 164, 164

    void UpdateValue();   // helper function for getting the value from the
              // method
    void UpdateCycleValue(); // helper function for getting the value from the
                 // method
};


#endif  // #ifdef modCPickMethod_h

