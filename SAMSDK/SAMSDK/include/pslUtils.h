/* -*- mode: c++ -*- */
#ifndef pslUtils_h
#define pslUtils_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes

#include <gruDirectionArrow.h>
#include <cowListString.h>
#include <gmlListComponent.h>
#include <omuVarrayPtr.h>

// Forward Declarations
class gslPlane;
class gslStLine;
class gslDot;
class gslMatrix;
class gslVector;
class omuPrimTuple;
class omuArguments;
class ftrPrimaryObject;
class ftrFeatureList;
class gmlFaceGI;
class dtuDatumPlane;
class gdyHitRecord;
class gdyDisplayRep;
class ftrFeatureList;
class ftrEvaluatedRep;
class gdyEditor;
class sesCDisplayOptions;
class g3dPoint;
class gdyCompositeHitSet;
// Function Declaration

/*todo
/// Create gslPlane from arguments
gslPlane* pslCreateGslPlane(const ftrPrimaryObject* flist,
			      omuPrimTuple& args,
			      const QString& planeKeyword,
			      const QString& sideKeyword,
			      bool readFlip =false,
			      bool onlyPlanar = true);

/// Create gslPlane from arguments with repr
gslPlane* pslCreateGslPlane(const ftrPrimaryObject* flist,
			      omuPrimTuple& args,
			      const QString& planeKeyword,
			      const QString& sideKeyword,
			      QString& repr,
			      bool readFlip =false,
			      bool onlyPlanar = true);

/// Create gslStLine from arguments
gslStLine* pslCreateGslLine(const ftrPrimaryObject* flist,
			      omuPrimTuple& args,
			      const QString& lineKeyword,
			      const QString& sideKeyword,
			      bool readFlip = false);

/// Create gslStLine from arguments with repr
gslStLine* pslCreateGslLine(const ftrPrimaryObject* flist,
			      omuPrimTuple& args,
			      const QString& lineKeyword,
			      const QString& sideKeyword,
			      QString& repr,
			      bool readFlip = false);
*/
/// Create gslDot from arguments
gslDot* pslCreateGslDot(
	const ftrPrimaryObject* poObject,
	omuPrimTuple& args,
	QString keyword = ""
);
/*
gslVector pslCreateVector(omuPrimTuple& tuple);

///   Create gslPlane from hit record
gslPlane* pslCreateGslPlane(  const ftrFeatureList* e,
				const gdyDisplayRep* d,
				const gdyHitRecord* hit,
				bool flip,
				bool onlyPlanar = true);

///   Create gslStLine from hit record
gslStLine* pslCreateGslLine(  const ftrFeatureList* e,
				const gdyDisplayRep* d,
				const gdyHitRecord* hit);
*/
///   Create gslDot from hit record
gslDot* pslCreateGslDot(const ftrFeatureList* e,
			     const gdyDisplayRep* d,
			     const gdyHitRecord* hit);

/*todo
///   Compute distance between a plane and a point.
///   Return +ve distance if the point is the side of the plane that the normal
///    is pointing to.  Otherwise return -ve distance.
double
pslDistanceBetweenPlaneAndPoint(
    const gmlFaceGI *face,                // given face
    gslMatrix face_xform,          // face transform
    const gslDot *point,                  // given point
    bool &on_plane,  // return TRUE if distance is less than tolerance
    double toler
);

///   Compute distance between a plane and a point.
///   Return +ve distance if the point is the side of the plane that the normal
///    is pointing to.  Otherwise return -ve distance.
double
pslDistanceBetweenPlaneAndPoint(
    const gmlFaceGI *face,                // given face
    gslMatrix face_xform,          // face transform
    const gslDot *point,                  // given point
    bool &on_plane    // return TRUE if distance is less than default tolerance
);

///   Compute distance between a plane and a point.
///   Return +ve distance if the point is the side of the plane that the normal
///    is pointing to.  Otherwise return -ve distance.
double
pslDistanceBetweenPlaneAndPoint(
    const dtuDatumPlane *dtm_plane,       // given datum plane
    const gslDot *point,                  // given point
    bool &on_plane,                        // return TRUE if distance is less than tolerance
    double toler
);

///   Compute distance between a plane and a point.
///   Return +ve distance if the point is the side of the plane that the normal
///    is pointing to.  Otherwise return -ve distance.
double
pslDistanceBetweenPlaneAndPoint(
    const dtuDatumPlane *dtm_plane,       // given datum plane
    const gslDot *point,                  // given point
    bool &on_plane   // return TRUE if distance is less than default tolerance
);


gruDirectionArrow
pslCreateArrow(
    const gdyHitRecord& hit,
    const ftrFeatureList& flist,
    const gdyDisplayRep& dispRep,
    bool flip,
    bool alongTangent = false     // will be used only for edges
);

/// find if a hit needs extra information about sidedness - Eg: a shell face
/// needs side info, but a solid face does not.
bool
pslHitNeedsSideInfo(
    const gdyHitRecord* hit,
    gdyDisplayRep* dispRep
);
*/
/// finds if a hit represents an interior entity - internal face for 3D and
/// internal edge for 2D,axi
bool pslHitIsInterior(
	const gdyHitRecord* hit,
	const ftrFeatureList* dispRep
);
/*
bool
pslHitsContainBeams( const ftrFeatureList *,
	 	      const gdyDisplayRep *,
		      const omuVarrayPtr & );

bool
pslHitIsBeam( const ftrFeatureList *,
	       const gdyDisplayRep *,
	       const gdyHitRecord * );
*/

void pslCopyRegionHitRecords(
	const omuVarrayPtr &selections,
	omuVarrayPtr &newArray
);

/// highlights geom and mesh hits
void pslHighlightHits(
	omuVarrayPtr &hits,
	gdyEditor* editor,
	bool tf,
	bool refresh,
	int highlightLevel
);

void pslHighlightInstance(
	int instId, 
	gdyEditor* editor,
	bool tf, 
	bool refresh,
	int highlightLevel
);

void pslClearHighlights(gdyEditor* editor, int highlightLevel, bool markers = false);

void pslDeleteHitRecords( omuVarrayPtr& hit_recs );

void pslAppendHits(omuVarrayPtr& hits, const omuVarrayPtr& newHits);
/*
/// get instance and feature ids corresponding to string:
/// instanceName.featureName or just featureName (in which case instName is
/// empty). To be used from a procedure only
void
pslGetIdsFromNames(const QString& instName,
		    const QString& featName,
		    int& instId,
		    int& featId);


/// Get the node number from the associated mesh for the gslDot. Return
/// false if it is not associated with a node
bool
pslGetNode(const ftrFeatureList& flist,
	    const gslDot& dot,
	    int& instanceId,
	    int& nodeLabel, 
                bool useLabels);

// Get Display Geom/Coords from a DOT and be puurty about it...
bool                                    // Is Point's Parent Displayed....
pslGetGslDotDisplayPoint(
                const ftrFeatureList& fl,  // to create hit record from...
                gslDot *dot,     // Will be Regenerated.....
                const cowListString &invInstances,   // invisible instances
                g3dPoint &point);   // display points


void 
pslConvertVarrayToHitSet(const omuVarrayPtr& array,
                          gdyCompositeHitSet& hitset);


/// returns the feature id that created the entity.
/// If the entity was created on a part and we are querying it on the instance,
/// then the instance id is returned.
int 
pslGetOwnerFeatId(const gdyHitRecord* hit, const ftrFeatureList& flist);

void
pslHighlightDot(gslDot* dot, bool highlight,int level);

int pslGetApproxNumberOfCoplanarEdges(const ftrEvaluatedRep & erep,
				       const gslPlane & plane,
				       int threshold, // number we would not like to exceed
				       bool & threshold_exceeded,
				       int upToFeat=-1);

//this method currently works only for geometry and element faces
//all other entities are ignored
void pslFindNeighboringFaces(const ftrFeatureList& flist,
                              const gdyCompositeHitSet& iHitSet,
                              gdyCompositeHitSet& oFaceHS);

void pslCheckEdges(const ftrFeatureList& flist,
                    const gdyCompositeHitSet& iEdgeHS,
                    gmlListComponent& oOrderedCoedges,
                    bool& oEdgesAreHybrid,
                    bool& oEdgesBranched,
                    bool& oEdgesHaveGaps,
                    bool& oClosedLoop,
                    int& oNumVertices,
                    uint& oStartVtxId,
                    uint& oEndVtxId,
                    uint& oEdgeInstanceId);
*/
#endif  // #ifdef pslUtils_h
