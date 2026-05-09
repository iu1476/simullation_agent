/* -*- mode: c++ -*- */
#ifndef gmlCaxUtils_h
#define gmlCaxUtils_h

//
// Includes
//


// Begin local includes

#include <caxStruct.h>
#include <cowListInt.h>
#include <cowListDouble.h>
#include <gmlGeometricComponent.h>
#include <gslPoint.h>
#include <gslMatrix.h>
#include <gslVector.h>
#include <gslBBox.h>
#include <omiBlkBitVect.h>
#include <omiBlkBitVectTrav.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <gmlListComponent.h>
#include <gmlEntityArray.h>

/// convert arrays
void gmlOmuToCax(const omuVarrayInt& omuArray, caxIntArray& CaxArray);

void gmlCaxToOmu(const caxIntArray& CaxArray, omuVarrayInt& omuArray);

void gmlOmuToCax(const gmlEntityArray& omuArray, caxENTITY_LIST& CaxVArray);

void gmlCaxToOmu(const caxENTITY_LIST& CaxVArray, gmlEntityArray& omuArray);

cowListInt gmlCaxToCow(caxIntArray* intArray);
caxIntArray gmlCowToCax(const cowListInt& cowArray);

void gmlListComponentToEntityList(
    const gmlListComponent& in,
    caxENTITY_LIST* out
);

//Funcitons moved from aci_CaxUtils
void CaxToBitVec(caxIntArray* pCaxArray, omiBlkBitVect* pBitVect);

caxIntArray BitVecToCax(const omiBlkBitVect& bitVect);

caxIntArray* BitVecToCax(const omiBlkBitVect* pBitVect);

void gmlGmlGcToCaxEntList(void** ppGcArray, int numGc, caxENTITY_LIST* pCaxEntList);

#define CAX_POINT_TO_GSL(caxPt, gslPt) \
    gslPt = gslPoint( (caxPt).coordpts[0], \
    (caxPt).coordpts[1], \
    (caxPt).coordpts[2]);

#define GSL_POINT_TO_CAX(gslPt, caxPt) \
    (caxPt).coordpts[0] = (gslPt).GetX(); \
    (caxPt).coordpts[1] = (gslPt).GetY(); \
    (caxPt).coordpts[2] = (gslPt).GetZ();

#define GSL_VECTOR_TO_CAX(gslVec, caxVec) \
    (caxVec).vector[0] = (gslVec).DeltaX(); \
    (caxVec).vector[1] = (gslVec).DeltaY(); \
    (caxVec).vector[2] = (gslVec).DeltaZ();

#define CAX_VECTOR_TO_GSL(caxVec, gslVec) \
    gslVec = gslVector((caxVec).vector[0],(caxVec).vector[1],(caxVec).vector[2]);

/// Vector conversions
caxVector GslToCax(const gslVector& gslVector);
gslVector CaxToGsl(const caxVector& caxVector);

/// Point conversions
caxPoint GslToCax(const gslPoint& gslPoint);
gslPoint CaxToGsl(const caxPoint& caxPoint);

// gslBBox utilities
caxBBox GslToCax(const gslBBox& gslBBox);
gslBBox CaxToGsl(const caxBBox& caxBBox);

/// array of points
caxPointArray GslToCax(const gslArrayPoint& points);
caxIntArray CowToCax(cowListInt& listint);
cowListInt CaxToCow(caxIntArray& caxArray);
caxDoubleArray CowToCax(cowListDouble& listdouble);
cowListDouble CaxToCow(const caxDoubleArray& caxArray);
gslArrayPoint CaxToGsl(const caxPointArray* pCaxPointArray);

/// Transform
caxTransform GslToCax(const gslMatrix& m);
gslMatrix CaxToGsl(const caxTransform& t);


#endif  // #ifdef gmlUtils_h