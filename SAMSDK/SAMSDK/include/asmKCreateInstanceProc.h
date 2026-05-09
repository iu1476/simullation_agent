/* -*- mode: c++ -*- */
//
// asmKCreateInstanceProc.h

#ifndef asmKCreateInstanceProc_h
#define asmKCreateInstanceProc_h


// Begin Local Includes

#include <asmKInstanceBaseProc.h>
#include <cowListString.h>
// End local includes

class asoKSceneManager;
class ftrFeatureList;
class gslBBox;
class gslMatrix;
class g3dPoint;
class modCDialogStep;
class modCWarningStep;

class asmKCreateInstanceProc : public asmKInstanceBaseProc
{
public:
    asmKCreateInstanceProc(asoKSceneManager* s);
    ~asmKCreateInstanceProc();

protected:
    ////////////////
    // Required virtuals from the base class.

    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void ValueChangedHook(const modCStep&);
    void CancelHook(const modCStep&);

private:
    /// create dialog step for displaying names of parts
    void StartDialogStep();

    /// Issue command to instance parts and auto-offset if necessary
    void SendInstancePartsCmd();

    void SendInstanceModelsCmd();

    void ProcessModels();
    /// Check validity of parts selected by user and if valid, send command
    void ProcessPartNames();

    /// Preview instance along with offset, if any
    void PreviewInstances();

    /// add display of part to the transient display rep for preview
    void AddTransientInstanceDisplay(
        const ftrFeatureList& assy_flist,
        const ftrFeatureList& part_flist,
        const gslMatrix& xform);

    /// Draw the preview 
    void UpdateTransientDisplay(const ftrFeatureList& assy_flist, const gslBBox& p_box);

    /// Update the scene and auto fit the contents
    void UpdateAndAutoFit(bool qUpdate);

private:
    modCDialogStep* partIdStep; // 2040, 255
    modCWarningStep* warningStep; // 2048, 256
    cowListString _partNames; // 2056
    cowListString _modelNames; // 2088
    cowListString _selPartNames; // 2120
    cowListString _selModelNames; // 2152
    bool loop; // 2184
    bool autoOffset; // 2185
    bool lightweight; // 2186
	bool isNullMesh;
    int dummyInstId; // 2188, 547 to create a dummy instance id for the preview
    // todo, int 2192, 548
};

#endif  // #ifdef asmKCreateInstanceProc_h