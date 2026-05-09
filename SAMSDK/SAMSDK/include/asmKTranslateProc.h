/* -*- mode: c++ -*- */
#ifndef asmKTranslateProc_h
#define asmKTranslateProc_h


//
// Begin Local Includes
//
#include <asmKTransformProc.h>
#include <gslVector.h>


//
// Forward declarations
//
class asoKSceneManager;
class modCStep;
class gslMatrix;
class gslPoint;
class omuPrimitive;

//
// Class to translate instances.
//
class asmKTranslateProc : public asmKTransformProc
{
public:
    ///
    // Constructs asmKTranslateProc object.
    //
    // sceneMgr - in - Pointer to assembly scene manager.
    //
    asmKTranslateProc(asoKSceneManager* sceneMgr);

    ///
    // Destructs asmKTranslate object.
    //
    ~asmKTranslateProc();

protected:
    ///
    // Installs hook to interact with the user.
    //
    // pArgs - in - Input arguments.
    //
    void InstallHook(const  omuPrimitive* pArgs);

    ///
    // Process step terminated events.
    //
    // step - in - Reference to the step.
    //
    void StepTerminatedHook(const modCStep& step);

    ///
    // Appends the rotation transform to the input transform.
    //
    // iNdx  - in - Index of the instance.
    // xForm - in - Transform to be appended.
    //
    void AppendNewTransform(int iNdx, gslMatrix& xForm);

    ///
    // Transforms the selected instances.
    //
    void TransformInstances();

    void BackupHook(const modCStep& step);

private:
    ///
    // Checks the validity of the input points.
    //
    // point1 - in - Reference to first point.
    // point2 - in - Reference to second point.
    //
    bool CheckValidity(const gslPoint& point1, const gslPoint& point2);

    ///
    // Sets the direction using the given points.
    //
    // point1 - in - Reference to first point.
    // point2 - in - Reference to second point.
    //
    void SetDirections(const gslPoint& point1, const gslPoint& point2);

private:
    //
    // Array of directional vectors for each selected instance.
    //
    gslArrayVector _dirs; // 2168

}; // Class asmKTranslateProc

#endif  // #ifdef asmKTranslateProc_h