/* -*- mode: c++ -*- */
#ifndef mgnKMeshModule_h
#define mgnKMeshModule_h

// Includes

// Begin local includes

#include <mduKModule.h>
#include <caxEnum.h>
#include <QString>


//
// Forward declarations
//
class asoKSceneManager;
class asoKScene;

class maxMedialAxis;
class mshMesh;

class ftrFeatureList;
class ftrFeature;

class asoKAssembly;

class gmlGeometricComponent;
class gmlGeometricModel;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlInterestingPoint;
class gmlInstanceGC;

//class edtK_ModeFactory;

// Commands

//
// Forward declarations
//

class asoKSceneManager;

// Class definition

class mgnKMeshModule : public mduKModule
{

public:

    // Constructor and destructor:

    mgnKMeshModule();
    ~mgnKMeshModule();

    ///////////////////////////////////////////////
    // Module interface for activation/deactivation
    virtual void Initialize(void);
    virtual void New();       // respond to New menupick and reinit held state

    static void FileSaveCB();

    ftrFeatureList* GetCurrentPart() const;
    void SetCurrentModel(ftrFeatureList*);

    ///////////////////////////////////
    // Rules for Scene Maagement.

    // seeding data
    int NumElem() const;
    double EdgeSeedSize() const;
    double EdgeMinSeedSize() const;
    double EdgeMaxSeedSize() const;
    double LFRatio() const;

    /*todo
    mutEdgeDensityStatus SeedsConstraints() const;
    */
    void SetNumElem(const int num_elem);
    void SetEdgeSeedSize(const double);
    void SetEdgeMinSeedSize(const double);
    void SetEdgeMaxSeedSize(const double);
    void SetLFRatio(const double lf_ratio);
    /*todo
    void SetSeedsConstraints(const mutEdgeDensityStatus constraints);
    */
    bool NewPart() const;
    void SetNewPart(bool);

    bool PromptUserDeleteMesh() const;
    void SetPromptUserDeleteMesh(const bool flag);

    // Interface for data access:

    static mgnKMeshModule* Module();

protected:

    // Member functions for module-specific operations:

    void SpecificActivation();
    void SpecificDeactivation();

private:

    // Static member:

    static mgnKMeshModule* theModule;  // the sole object of this class

    bool newPart; // 72

    // an integer  id used by the mesh sweeping task to identify the
    // coedge that it's edge seeds were modified.
    int index; // 76, 19


    ////////////////////////////////////////////////
    // Default parameters for seeding
    int numElem;                            // 80, 20 default is set to 4
    double lFRatio;                         // 88, 11 default is set to 2.0
    double edgeSeedSize;                    // 96, 12 Default unitialized == -1
    double edgeMinSeedSize;                 // 104, 13 Default unitialized == -1
    double edgeMaxSeedSize;                 // 112, 14 Default unitialized == -1

    /*todo
    mutEdgeDensityStatus seedsConstraints; // default is adjustable- free
    */

    ///////////////////////////////////////////////////
    // Default parameters for smoothing
    bool toSmooth;           // 132, default is true
    int maxIter;           // 136, 34 default is 5
    double stoppingTol;      // 144, 18 default is 0.1
    double weight;           // 152, 19 default is 0.0 - laplacian smoothing


    // flag to indicate whether the user wishes to be prompted before mesh is deleted
    // within some of the mesh module procedure
    bool promptUserDeleteMesh; // 184

    void SynchronizeSeeds()const;

    // Copy constructor and operators with no definitions:
    mgnKMeshModule(const mgnKMeshModule&);
    mgnKMeshModule& operator=(const mgnKMeshModule&);
    int operator==(const mgnKMeshModule&) const;
    int operator!=(const mgnKMeshModule&) const;

};

//
// Inline methods
//

inline mgnKMeshModule* mgnKMeshModule::Module()
{
    return (theModule);
}

//
// Callback to add Mesh data editor to a scene
//
void mgnKCreateMeshDataEditorCB(asoKScene*);

#endif  // #ifdef mgnKMeshModule_h