/* -*- mode: c++ -*- */
#ifndef bmeFEMUtils_h
#define bmeFEMUtils_h

// Begin local includes

#include <bmeFEMConnect.h>
#include <bmeTrussBeamData.h>
#include <g3dVector.h>
#include <bmeTypes.h>
#include <utiCoordCont3D.h>
#include <cowMapInt2Double.h>

//
// Forward declarations
//
class bmeFEMFaceList;
class bmeFEMEdgeList;
class bmeFEMElemList;
class shpShape;
class dtuDatumCsys;
class g3dPoint;
class g3dXForm;
class gslVector;
class utlRegionMassProps;

// Feature angle utilities for mesh picking
struct bmeFaceStack
{
    ElementFaceEdge face;
    float x;
    float y;
    float z;
};

void bmeSetBoundedFaces(
    const bmeFEMFaceList& extFaceList, //bmeFEMFaceList (faces only)
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    float feature_angle,
    ElementFaceEdge seed,
    bool ignore,
    bmeFEMFaceList& picklist
);


void bmeSetBoundedIntFaces(
    const bmeFEMFaceList& flist,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    float feature_angle,
    ElementFaceEdge seed,
    bool ignore,
    bmeFEMFaceList& picklist
);

bool
bmeGetQuickFaceVector(const shpShape* elemShape,
    unsigned int faceIdx,
    unsigned int testEdge,
    const int* elemConn,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    float* normal,
    float& normMag);

bool bmeGetCrossQuadFaceVector(const shpShape* elemShape,
    unsigned int faceIdx,
    const int* elemConn,
    const utiCoordArray3D* nodeCoords,
    float dMag[3],
    const utiCoordArray3D* deformations,
    float* normal,
    float& normMag);

bool bmeCompareNormals(const bmeFaceStack* face1, const bmeFaceStack* face2, float tol);

double
bmeCalculateArea(const bmeFEMFaceList*,
    const g3dXForm& iPartXForm,
    double& oShellArea,
    double& oShellAreaTimesX, double& oShellAreaTimesY, double& oShellAreaTimesZ,
    double& oSolidFaceArea,
    double& oSolidAreaTimesX, double& oSolidAreaTimesY, double& oSolidAreaTimesZ,
    bool ignoreAxi = false);

void
bmeCalculateArea(const bmeFEMFaceList*,
    const g3dXForm& iPartXForm,
    utlRegionMassProps& massProp);

double
bmeCalculateVolume(const bmeFEMElemList*,
    double iThickness,
    double& oVolumeTimesX, double& oVolumeTimesY, double& oVolumeTimesZ,
    const g3dXForm& iPartXForm,
    bool iCalculateInertiaAlso,
    // Setting the above to true may increase CPU time substantially.
    double& oIxx, double& oIyy, double& oIzz, // excludes density
    double& oIxy, double& oIyz, double& oIzx, // excludes density
    bool& oSomeElemsSkipped,
    bool ignoreAxi = false);

void
bmeCalculateVolume(const bmeFEMElemList*,
    const g3dXForm& iPartXForm,
    double iThickness,
    double iDensity,
    bool iCalculateInertiaAlso,
    utlRegionMassProps& massProp,
    bool& oSomeElemsSkipped);

double
bmeCalculateMass(const bmeFEMElemList*,
    double iThickness,
    double iDensity,
    double iMassPerUnitArea,
    double& oMassTimesX, double& oMassTimesY, double& oMassTimesZ,
    const g3dXForm& iPartXForm,
    bool& oSomeElemsSkipped, double& oMassFromAreaDensity,
    bool ignoreAxi = false);

void
bmeCalculateMass(const bmeFEMElemList*,
    const g3dXForm& iPartXForm,
    double iThickness,
    double iDensity,
    double iMassPerUnitArea,
    utlRegionMassProps& massProp,
    bool& oSomeElemsSkipped);
void
bmeCalculateMassOfBeamsAndTrusses(const bmeFEMElemList*,
    const g3dXForm& iPartXForm,
    const bmeTrussOrBeamData*,
    const int* ipElemMapList,
    const double* ipVectorList,
    double& oProfileCrossSectionArea,
    double& oVolume,
    double& oVolumeTimesX, double& oVolumeTimesY, double& oVolumeTimesZ,
    double& oMass,
    double& oMassTimesX, double& oMassTimesY, double& oMassTimesZ,
    double& oIxx, double& oIyy, double& oIzz,
    double& oIxy, double& oIyz, double& oIzx,
    bool& oElemsMissingOrientations);

void
bmeCalculateMassOfBeamsAndTrusses(const bmeFEMElemList*,
    const g3dXForm& iPartXForm,
    const bmeTrussOrBeamData*,
    const int* ipElemMapList,
    const double* vectorList,
    utlRegionMassProps& massProp,
    bool& oElemsMissingOrientations);
void
bmeCalculateMassProperties(const bmeFEMElemList*,
    double iThickness,
    double iDensity,
    double iMassPerUnitArea,
    double& oVolume,
    double& oVolumeTimesX, double& oVolumeTimesY, double& oVolumeTimesZ,
    const g3dXForm& iPartXForm,
    double& oIxx, double& oIyy, double& oIzz, // includes density
    double& oIxy, double& oIyz, double& oIzx, // includes density
    double& oMass,
    double& oMassTimesX, double& oMassTimesY, double& oMassTimesZ,
    bool& oSomeElemsSkipped, double& oMassFromAreaDensity);

void
bmeCalculatePointMassInertia(const g3dPoint& iPoint, // location of the mass element within the part instance
    double iMass,
    const dtuDatumCsys& iCsys, // point mass/inertia csys w.r.t. part instance
    double& ioIxx, double& ioIyy, double& ioIzz,
    double& ioIxy, double& ioIyz, double& ioIzx,
    const g3dXForm& iPartXForm); // part or instance transform

void
bmeCalculateLength(const bmeFEMEdgeList*,
    const g3dXForm& iPartXForm,
    double& oLength,
    double& oLengthTimesX, double& oLengthTimesY, double& oLengthTimesZ);

void
bmeCalculateLength(const bmeFEMElemList*,
    const g3dXForm& iPartXForm,
    double iOffsetX, double iOffsetY, double iOffsetZ,
    double& oLength,
    double& oLengthTimesX, double& oLengthTimesY, double& oLengthTimesZ,
    double& oIxx, double& oIyy, double& oIzz,
    double& oIxy, double& oIyz, double& oIzx);

double
bmeCalNonStructuralMassPerVolume(const bmeFEMElemList*,
    double iMassPerVolume,
    const g3dXForm& iPartXForm,
    const cowMapInt2Double& iElementClass2Thickness,
    double& oMassTimesX, double& oMassTimesY, double& oMassTimesZ,
    double& oIxx, double& oIyy, double& oIzz,
    double& oIxy, double& oIyz, double& oIzx,
    bool useTotalMass = false,
    double iTotalMass = 0.0);

double
bmeCalNonStructuralMassPerLength(const bmeFEMEdgeList*,
    double iMassPerLength,
    const g3dXForm& iPartXForm,
    double& oMassTimesX, double& oMassTimesY, double& oMassTimesZ,
    double& oIxx, double& oIyy, double& oIzz,
    double& oIxy, double& oIyz, double& oIzx);

double
bmeCalNonStructuralMassPerLength(const bmeFEMElemList*,
    double iMassPerLength,
    const g3dXForm& iPartXForm,
    double& oMassTimesX, double& oMassTimesY, double& oMassTimesZ,
    double& oIxx, double& oIyy, double& oIzz,
    double& oIxy, double& oIyz, double& oIzx);

double
bmeCalNonStructuralMassPerArea(const bmeFEMFaceList*,
    double iMassPerArea,
    const g3dXForm& iPartXForm,
    double& oMassTimesX, double& oMassTimesY, double& oMassTimesZ,
    double& oIxx, double& oIyy, double& oIzz,
    double& oIxy, double& oIyz, double& oIzx);

bool
bmeElementsAre1D2D3DOnly(const bmeFEMElemList& iElemList);

bool
bmeElementsAreShellsOnly(const bmeFEMElemList& iElemList);

bool bmeGetShellElements(
    const bmeFEMElemList& iElemList,
    bmeFEMElemList& oShellElemList
);



#endif //bmeFEMUtils_h