/* -*- mode: c++ -*- */
#ifndef mgtElementOrientationUtils_h
#define mgtElementOrientationUtils_h

// Begin Local Includes

#include <omuVarrayPtr.h>
/*todo
#include <gruListArrowCOW.h>
*/
#include <gmlListComponent.h>
#include <gmlInstanceGC.h>
#include <gmeTypes.h>

//// End local includes

//
// Forward Declarations
//
class rgnKRegion;
class ptoKPart;
class gdyCompositeHitSet;
class gdyHitRecord;
class gcuScene;
class bmgHitRecord;
class QString;
class ftrFeatureList;
class ftrPrimaryObject;
class brpDisplayEditor;
class mgtMeshPart;

bool mgtIsAxiSymmetric(const ftrPrimaryObject* po);

bool mgtAnyNormalFlippable(const ftrPrimaryObject* po, bool queryOnly = false);
bool mgtAnyNormalFlippable(const mgtMeshPart& part, bool queryOnly = false);

bool mgtElemNormalFlippable(const ptoKPart* part,
	const gcuScene* scene,
	gdyHitRecord* hit);

bool mgtAllNormalsFlippable(
	const ptoKPart* part,
	const omuVarrayPtr& omuhits,
	const gcuScene* scene
);

bool mgtAllElements2D(
	const ptoKPart* part,
	const omuVarrayPtr& omuhits,
	const gcuScene* scene
);

bool mgtAnyTangentFlippable(const ftrPrimaryObject* po);
bool mgtAnyTangentFlippable(const mgtMeshPart& po);

bool mgtAllTangentsFlippable(
	const ptoKPart* part,
	const gcuScene* scene,
	gdyHitRecord* hit
);

void mgtFlipNormal(
	ftrPrimaryObject* part, 
	const gdyCompositeHitSet& compHitSet, 
	const bmgHitRecord* refElemHit = 0
);

void mgtFlipTangent(ftrPrimaryObject* part,
	const gdyCompositeHitSet& compHitSet,
	const bmgHitRecord* refElemHit = 0);

void mgtFlipElementOrientation(ftrPrimaryObject* part,
	const gdyCompositeHitSet& compHitSet,
	const bmgHitRecord* refElemHit,
	gmeFlipType method);

void mgtFlipOrphanElementOrientation(ftrPrimaryObject* part,
	const gdyCompositeHitSet& compHitSet,
	const bmgHitRecord* refElemHit,
	gmeFlipType method);

void mgtFlipNativeElementOrientation(ftrPrimaryObject* part,
	const gmlListInstanceGC& gcs,
	gmeFlipType method);

bool mgtIsOrphanMeshPart();

void mgtSortFacesBySense(const ptoKPart* part,
	gmlListComponent& flip_faces,
	gmlListComponent& unflip_faces);


void mgtSortFacesBySense(
	const ptoKPart* part,
	omuVarrayPtr& flip_faces,
	omuVarrayPtr& unflip_faces,
	omuVarrayPtr& regular_faces
);


void mgtSortFacesBySense(const ftrPrimaryObject* po, brpDisplayEditor* geom_ed);

bool mgtHas2DUnflippableRgns(
	const ptoKPart* part,
	const omuVarrayPtr& omuhits,
	const gcuScene* scene
);

#endif  // #ifdef rgnKElementOrientationUtils_h