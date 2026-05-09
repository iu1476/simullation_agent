/* -*- mode: c++ -*- */
#ifndef rgnKRegionProc_h
#define rgnKRegionProc_h
// File Name: rgnKRegionProc.h
// 
// Description:
//
//     This is a base class for all the Region Procedures. 
//

//
// Begin Local Includes
//
#include <modCPickProcedure.h>
#include <gmlGeometricModelVarray.h>

#include <bdoTypes.h>

//
// Constants
//
class gdyEditor;
class ftrFeature;
class rgnFSet;
class ftrFeatureList;
class ftrPrimaryObject;

class brpPickStep;
class bmgPickStep;
class modCErrorStep;
class rgnKCommandObj;
class brpDisplayEditor;
class bmgMeshEditor;
class gdyCompositeHitSet;

//
// Class definition
//

class rgnKRegionProc : public modCPickProcedure
{
public:

    // Constructors, Destructor
    rgnKRegionProc();
    virtual ~rgnKRegionProc();

protected:

    enum EnmMsgContext 
    {
        CreateContext,
        EditContext
    };

    virtual void InstallHook(const omuPrimitive*) = 0;
    virtual void StepTerminatedHook(const modCStep&) = 0;

    // Get command object
    rgnKCommandObj* GetCommandObject() { return cmdObj; }

    // Check client data
    bool CheckClientData();
    bool CheckRegion(const rgnFSet* set);

    void PrintSetInfoMessage(const QString& setName,
        const gdyCompositeHitSet& hitset,
        EnmMsgContext which) const;

    void PrintSurfaceInfoMessage(const QString& surfName,
        const gdyCompositeHitSet& hitset,
        EnmMsgContext context) const;

    bool POHasMesh() const { return _poHasNativeMesh || _poHasOrphanMesh; }
    bool POHasNativeMesh() const { return _poHasNativeMesh; }
    bool POHasOrphanMesh() const { return _poHasOrphanMesh; }

    // Turn on native mesh display if not already on.  If turned on here, it
    // will be automatically turned off when the procedure terminates,
    // or when this method is called again with FALSE.
    void ActivateNativeMeshDisplay(bool tf = true);

    // FeatureList Client etc.
    const ftrPrimaryObject* primObj; // 1848, 231
    const ftrFeatureList* flist; // 1856, 232
    gdyEditor* editor; // 1864, 233
    QString setName; // 1872, 234; 1880, 235 Name of the set

    brpDisplayEditor* brpEditor; // 1888, 236 Geometry Editor
    bmgMeshEditor* bmeEditor; // 1896, 237 Mesh Editor

private:

    // Command Object
    rgnKCommandObj* cmdObj; // 1904, 238

    bool _poHasNativeMesh; // 1912
    bool _poHasOrphanMesh; // 1913
    bool _turnedOnNativeMeshDisplay; // 1914
};

#endif  // #ifdef rgnKRegionProc_h