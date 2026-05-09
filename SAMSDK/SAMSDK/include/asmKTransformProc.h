/* -*- mode: c++ -*- */
#ifndef asmKTransform_h
#define asmKTransform_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <asmKInstanceBaseProc.h>
#include <gslPoint.h>

//
// Forward Declarations
//
class asoKSceneManager;
class ftrFeatureList;
class modCStep;
class modCDialogStep;
class modCYesNoStep;
class modCWarningStep;
class pslPickStep;

//
// Base class to handle transform related operations.
//
class asmKTransformProc : public asmKInstanceBaseProc
{
public:
    ///
    // Step sequences. Derived class should use asmKTransformProc::LAST_STEP
    // as the first enumeration value for its steps.
    //
    enum
    {
        PICK_INSTANCES_STEP = 1,
        PICK_START_POINT_STEP = 2,
        PICK_END_POINT_STEP = 3,
        SHOW_PREVIEW_STEP = 4,
        CONSTRAINT_WARNING_STEP = 5,
        NO_PREVIEW_WARNING_STEP = 6,
        LAST_STEP = 7
    };

public:
    ///
    // Constructs asmKTransformProc object.
    //
    asmKTransformProc(asoKSceneManager* sceneMgr);

    ///
    // Destructs asmKTransformProc object.
    //
    virtual ~asmKTransformProc();

protected:
    ///
    // Process back up event.
    //
    // step - in - Reference to the step.
    //
    void BackupHook(const modCStep& step);

    ///
    // Process cancel hook event.
    //
    // step - in - Reference to the step.
    //
    virtual void CancelHook(const modCStep& step);

    ///
    // Clears highlights.
    //
    virtual void ClearHighlights();

    ///
    // Checks if the selected instances is fixed by a constraint.
    //
    bool HasFixedInstance() const;

    ///
    // Displays constraint warning.
    //
    // warningMsg - in - Warning message.
    //
    void DisplayConstraintWarning(const QString& warningMsg);

    ///
    // Creates the preview step.
    //
    // NOTE: This method will warn the user if it can present preview to the
    //       user. If no preview warning message has been set turned off, it
    //       will transform the instances.
    //
    void CreatePreviewStep();

    ///
    // Process the no preview warning step.
    //
    void ProcessNoPreviewWarningStep();

    ///
    // Process the preview step.
    //
    void ProcessPreviewStep();

    ///
    // Transforms the selected instances.
    //
    virtual void TransformInstances() = 0;

private:
    ///
    // Applies transform to the selected instances.
    //
    void ApplyTransform();

protected:
    //
    // Pointer to pick start point of axis of rotation.
    //
    pslPickStep* _pickPoint1Step; // 2040, 255

    //
    // Pointer to pick end point of axis of rotation.
    //
    pslPickStep* _pickPoint2Step; // 2048, 256

    //
    // Pointer to Ok step.
    //
    modCYesNoStep* _okStep; // 2056, 257

    //
    // Pointer to constraint warning step.
    //
    modCWarningStep* _constraintWarningStep; // 2064, 258

    //
    // Pointer to no preview warning step.
    //
    modCDialogStep* _noPreviewStep; // 2072, 259

    //
    // Start point of rotation axis.
    //
    gslPoint _point1; // 2080, 260

    //
    // End point of rotation axis.
    //
    gslPoint _point2; // 2120, 265

    //
    // Convert constraints flag.
    //
    bool _convertConstraints; // 2160

    //
    // Flag to always ignore no preview warning message.
    //
    static bool _alwaysIgnoreNoPreviewMsg;

}; // Class asmKTransformProc

#endif // #ifndef asmKTransformProc_h