/* -*- mode: c++ -*- */
#ifndef visKPickProc_h
#define visKPickProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKPickProc.h
// 
// Description:
//
//    This file contains the definition of the visKPickProc class.
//    This class abstract pick procedures in the visualization module.

//
// Includes
//

//
// Begin Local Includes
//
#include <modCPickProcedure.h>
#include <visCEnums.h>

//
// Forward Declarations
//
class modCDialogStep;
class modCErrorStep;
class gdyEditor;
class gdyCompositeHitSet;
class odmModel;
class visKSceneControl;

//
// Class definition
//
class visKPickProc : public modCPickProcedure
{
public:
    visKPickProc();
    virtual ~visKPickProc();

protected:
    int editType; // 1848, 462
    gdyEditor* editor; // 1856, 232
    bool pickCoords; // 1864

    bool UpdateCurrentPickingEditors();

    const visKSceneControl* GetCurrentSceneControl() const;
    const odmModel* GetCurrentModel() const;
    virtual void AddSpecialOptions() {};
    bool CheckIfOdbDisplayed();

};
#endif  // #ifdef visKPickProc_h