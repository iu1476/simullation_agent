/* -*- mode: c++ -*- */
#ifndef brpUtils_h
#define brpUtils_h

//
// Includes
//

// Begin local includes

/* todo
#include <gmlIVertex.h>
#include <gmlICoedge.h>
#include <gmlIFace.h>
#include <gmlICell.h>
*/
#include <cowListInt.h>
#include <cowListString.h>
/* todo
#include <gdyReinforcement.h>
*/
#include <gdyTypes.h>
#include <gmlInstanceGC.h>
#include <gmlCompType.h>
#include <gdyCompositeHit.h>
#include <cowMapInt2ListInt.h>
#include <gmlListComponent.h>
#include <omiSingleton.h>
/* todo
#include <SMABasUtlNumFormat.h>
*/

// Forward Declarations
class gmlGeometricComponent;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlCellGI;
class ftrFeatureList;
class brpHitRecord;
class dtfHitRecord;
class omuPrimTuple;
class omuArguments;
class ftrEvaluatedRep;
class ftrPrimaryObject;
class gdyDisplayRep;
class gmlInstanceGC;
class dtuDatum;
class dtuDatumPoint;
class dtuDatumAxis;
class dtuDatumPlane;
class dtuDatumCsys;
class gslBBox;
class gdySingleCompHit;
class gdyCompositeHit;
class gdyCompositeHitSet;
class basMdb;
class dtmCDatumRef;
struct caxENTITY_LIST;

// format object singletom class for brp reprs
class brpFormatData : public omiSingleton<brpFormatData>
{

    friend class omiSingleton<brpFormatData>;
    brpFormatData();

public:
    /* todo
    SMABasUtlNumFormat _reprFormat;
    */
};



// Function Declaration

// Get GC from omuPrimTuple
const gmlVertexGI* brpGetVertexAndInstId(
    const ftrEvaluatedRep* erep,
    omuPrimTuple& tuple,
    int& instId);
const gmlVertexGI* brpGetVertexAndInstId(
    const ftrEvaluatedRep* erep,
    omuArguments& tuple,
    const QString& keyword,
    int& instId);
const gmlVertexGI* brpGetVertexGI(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
const gmlVertexGI* brpGetVertexGI(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword);
const gmlCoedgeGI* brpGetCoedgeGI(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
const gmlCoedgeGI* brpGetCoedgeGI(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword);

const gmlFaceGI* brpGetFaceGI(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
const gmlFaceGI* brpGetFaceGI(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword,
    int& oInstId);

const gmlCellGI* brpGetCellGI(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
const gmlCellGI* brpGetCellGI(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword);

const gmlGeometricComponent* brpGetGC(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
const gmlGeometricComponent* brpGetGC(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword);

gmlInstanceGC brpGetInstanceGC(const ftrEvaluatedRep*,
				 omuPrimTuple&);

gmlInstanceGC brpGetInstanceGC(const ftrEvaluatedRep*,
	                         omuArguments&,
				 const QString& keyword);

void brpGetListInstanceGC(const ftrEvaluatedRep*,
			   omuArguments&,
			   const QString& keyword,
			   gmlListInstanceGC&);


// Get pid and id
void brpGetBrpIds (const gmlGeometricComponent* cep,
		    uint& pid,
		    uint& id);

// Get GC from hit record
const gmlVertexGI* brpGetVertexGI(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
const gmlCoedgeGI* brpGetCoedgeGI(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
const gmlFaceGI* brpGetFaceGI(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
const gmlCellGI* brpGetCellGI(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
const gmlGeometricComponent* brpGetGC(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
gmlInstanceGC brpGetInstanceGC(
    const gdyDisplayRep*,
    const brpHitRecord* hit);

// create hit record
brpHitRecord* brpCreateHitRecord (uint instanceId, 
                                    const gmlGeometricComponent*);


// The following functions would replace some/all of the above functions
// They return a geu_GC instead of a gmlGC.

/* todo
// Get GC from omuPrimTuple or an omuArguments with keyword
gmlIVertex brpGetVertex(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
gmlIVertex brpGetVertex(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword);

gmlICoedge brpGetCoedge(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
gmlICoedge brpGetCoedge(
    const QString& keyword, // diff convention to pacify compiler
    const ftrEvaluatedRep*,
    omuArguments&);
gmlICoedge brpGetCoedge(
    const ftrEvaluatedRep*,
    omuPrimTuple&,
    bool&);     // backward compatibility support: the returned value will 
// indicate whether the curve's sense has been reversed
gmlICoedge brpGetCoedge(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword,
    bool&);     // backward compatibility support: the returned value will  

gmlIFace brpGetFace(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
gmlIFace brpGetFace(
    const QString& keyword, // diff convention to pacify compiler
    const ftrEvaluatedRep* erep,
    omuArguments& args);
gmlIFace brpGetFace(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword,
    bool&);    // backward compatibility - does sense agree
gmlIFace brpGetFace(
    const ftrEvaluatedRep*,
    omuArguments&,
    bool&);    // backward compatibility - does sense agree

gmlICell brpGetCell(
    const ftrEvaluatedRep*,
    omuPrimTuple&);
gmlICell brpGetCell(
    const ftrEvaluatedRep*,
    omuArguments&,
    const QString& keyword);

// Get GC from hit record
gmlIVertex brpGetVertex(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
gmlICoedge brpGetCoedge(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
gmlIFace brpGetFace(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
gmlICell brpGetCell(
    const gdyDisplayRep*,
    const brpHitRecord* hit);
    */
// Get GC from hit record and evaluated rep
const gmlVertexGI* brpGetVertexGI( 
    const ftrEvaluatedRep&,
    const brpHitRecord& hit);
/*todo
const gmlCoedgeGI* brpGetCoedgeGI(
    const ftrEvaluatedRep&,
    const brpHitRecord& hit);
const gmlFaceGI* brpGetFaceGI(
    const ftrEvaluatedRep&,
    const brpHitRecord& hit);
const gmlCellGI* brpGetCellGI(
    const ftrEvaluatedRep&,
    const brpHitRecord& hit);
const gmlGeometricComponent* brpGetGC(
    const ftrEvaluatedRep&,
    const brpHitRecord& hit);
    */

dtuDatum* brpGetDatum(const ftrEvaluatedRep* erep,
			omuPrimTuple& tuple, uint& inst_id);

bool brpReadDatum(const ftrEvaluatedRep* erep,
		   omuPrimTuple& tuple, uint& inst_id, 
		   const gslBBox& geom_box, 
		   dtuDatum* out);

bool brpReadDatum(const ftrEvaluatedRep* erep,
		   omuArguments& tuple,
		   const QString& keyword,
		   uint& inst_id, 
		   const gslBBox& geom_box, 
		   dtuDatum* out);

bool brpReadDatum(omuArguments& args,
		   const basMdb& mdb,
		   dtmCDatumRef& dr,
		   const QString& keyword );

const gmlGeometricModel* brpConstGetGM(const ftrEvaluatedRep* erep,
					 uint inst_id);

gmlGeometricModel* brpGetGM(ftrEvaluatedRep* erep, uint inst_id);

uint brpNumDatums(const ftrEvaluatedRep* erep, uint inst_id);
void brpGetDatumIds(const ftrEvaluatedRep* erep, uint inst_id,
		     cowListInt& ids);

dtuDatum* brpMakeDatum(const ftrFeatureList& flist, 
			 const dtfHitRecord& hit);

int brpGetGeometryIndex(const ftrEvaluatedRep& erep,
			 const brpHitRecord& record);

int brpGetSurfaceIndex(const ftrEvaluatedRep& erep,
			const brpHitRecord& record);


int brpGetCopiedAcisBodyList(const ftrPrimaryObject &po,
			      omuVarrayPtr &xforms, 
			      caxENTITY_LIST& caxbodies,
                              bool iRemoveAttachments = true);

//sees if any reinforcements are present
bool brpHasReinforcements(const ftrFeatureList& iFlist,
                           int iInstanceId);
/* todo
// Returns the names of reinforcements on the GC
cowListString brpGetReinforcementsOnGC( const gmlGeometricComponent*,
					  const gdyReinforcementArray& rArr,
					  bool edgePartners = true);
*/

// Returns the reinforcement names and set ids associated with it
void brpGetReinforcementsOnGC ( const gmlGeometricComponent* gc,
				 int instId,
				 const ftrFeatureList& flist,
				 cowListString& reinfNames,
				 cowListInt& setIds,
				 bool edgePartners = true);

cowListString brpGetReinforcementsOnGC ( const gmlGeometricComponent* gc,
					   int instId,
					   const ftrFeatureList& flist,
					   bool edgePartners = true);

bool brpGCHasReinforcement(const gmlGeometricComponent* gc,
			    int instId,
			    const ftrFeatureList& flist,
			    bool edgePartners = true);

bool brpCoedgeAndPartnerSetIds( const gmlGeometricComponent *gc,
				 cowListInt& setIds);

	
brpHitRecord* brpGeomHitRecord(const ftrEvaluatedRep* erep, 
				 omuPrimTuple& tuple);

void brpFixFaceNormalIfInterior(const gmlFaceGI* face, 
				 gslVector& normal);


const gmlCellGI* brpGetNeighborCell(const gmlFaceGI* face, 
				      gdySurfType st);

const gmlCoedgeGI* brpGetPartnerCoedge(const gmlCoedgeGI* edge, 
					 gdySurfType st);

int brpExpandSetPick(const gmlGeometricModel* gm,
		      const gdyCompositeHit& seed_pick,
		      gdyDisplayRep *rep,
		      gdyCompositeHitSet& expanded_pick);

int brpExpandCurvaturePick(const gmlGeometricModel* gm,
			    const gdyCompositeHit& seed_pick,
			    gdyDisplayRep *rep,
			    gdyCompositeHitSet& expanded_pick,
			    bool external = true, bool internal = true);

int brpAmbiguousHitsByAngle(const gmlGeometricModel* gm, double angle,
			     const gdyCompositeHit& seed_pick,
			     bool internal_flag, bool external_flag, 
			     bool skinsOnly, gdyDisplayRep * rep,
			     gdyCompositeHitSet& all_picks,
			     gdyCompositeHitSet& expanded_pick);

// empty domainArray means use full gm
int brppropagateHitsByAngle(const gmlGeometricModel* gm,  
			     double feature_angle,   // 0..90 degrees
			     const gdySingleCompHit& seed_pick, 
			     bool internal_flag, bool external_flag,
			     bool skinsOnly, gdyDisplayRep * rep,
			     gdyCompHitType picktype, //entity type to pick
			     gdyCompositeHitSet& expanded_picks,
			     const omuVarrayPtr& domainArray);

//This method only accounts for geometry and reference points
//Ideal for sets as they do not support datum points
int brpConvertCompHitSetToBrp(const gdyCompositeHitSet* comp_set,
			       omuVarrayPtr& brps);

// int brpConvertCompHitSetToHitRecords(const gdyCompositeHitSet* comp_set,
//                                       omuVarrayPtr& hits);

bool brpConvertCompHitSetToGml(const gdyCompositeHitSet* comp_set,
				const ftrEvaluatedRep& evalRep,
				gmlListInstanceGC& out
    );

    
void brpConvertGmlToCompHitSet(gdyCompositeHitSet* comp_set,
				const gmlListInstanceGC& out
    );
    


gmlCompType brpgetCompType(
    const gdyCompositeHit* comphit);

// does lower-dimension entity bound higher-dimension entity
bool brpisBoundingEntity(const gmlGeometricModel* gm,
			  const gdySingleCompHit * lower,
			  const gdySingleCompHit * higher);

void brpGetAcisEntities(const omiBlkBitVect* bits,
			 gdyCompHitType hitType,
			 const gmlGeometricModel* gm,
			 omuVarrayPtr& acisEntities );

void brpsplitOmuArray(const omuVarrayPtr& all,
		       omuVarrayPtr& vertices,
		       omuVarrayPtr& edges,
		       omuVarrayPtr& faces,
		       omuVarrayPtr& cells,
		       omuVarrayPtr& refPts);
bool 
brpCylinderContainsBBox(const g3dVector& cylCenter1, 
					   const g3dVector& cylCenter2, 
				       const float cylRadius, 
					   const gslBBox& bbox);
#endif  // #ifdef brpUtils_h


