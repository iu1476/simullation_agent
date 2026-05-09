/* -*- mode: c++ -*- */
#ifndef dtmFFeatDatumPlane_h
#define dtmFFeatDatumPlane_h

//
// Includes
//

// Begin local includes
#include <dtmFFeatDatum.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <dtmFDatumEnums.h>
#include <omuPrimEnum.h>
#include <clsUid.h>

//
// Constants
//

// Method types
enum dtmFDtmplType
{
	dtmF_DTMPLNPLANEPOINT,
	dtmF_DTMPLNPLANEOFFSET,
	dtmF_DTMPLNEDGEPOINT,
	dtmF_DTMPLNTWOPOINT,
	dtmF_DTMPLNPRINCPLANE,
	dtmF_DTMPLNTHREEPOINTS,
	dtmF_DTMPLNPOINTNORMAL,
	dtmF_DTMPLNPLANEROTATION
};


//
// Forward Declarations
//
class gslPlane;
class gslStLine;
class gslDot;
class gdyEditor;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class dtmFFeatDatumPlane : public dtmFFeatDatum
{
public:
	// Constructors
	dtmFFeatDatumPlane(	 // Parallel to Face/DatumPlane and thru Vertex/DatumPoint
		ftrFeatureList*,
		const gslPlane*,
		const gslDot*,
		uint pnum);

	dtmFFeatDatumPlane(	 // Parallel to Plane and given offset 
		ftrFeatureList*,
		const gslPlane*,
		double,
		uint pnum);

	dtmFFeatDatumPlane(	 // Thru an Edge and a Vertex
		ftrFeatureList*,
		const gslStLine*,
		const gslDot*,
		uint pnum);


	// N.B. The only diff between previous and this constructor is the
	// order of arguments. 
	dtmFFeatDatumPlane(	 // Thru point and normal
		ftrFeatureList*,
		const gslDot*,
		const gslStLine*,
		uint pnum);

	dtmFFeatDatumPlane(	 // Thru Midpnt of two vtx & normal to common line. 
		ftrFeatureList*,
		const gslDot*,
		const gslDot*,
		uint pnum);

	dtmFFeatDatumPlane(	 // Thru three points 
		ftrFeatureList*,
		const gslDot*,
		const gslDot*,
		const gslDot*,
		uint pnum);

	dtmFFeatDatumPlane(	 // As a Principle ftrPlane
		ftrFeatureList*,
		const dtmFPrincipalPlaneEnm,
		double offset,
		uint pnum);

	dtmFFeatDatumPlane(	 // by plane rotation
		ftrFeatureList*,
		const gslPlane*,
		const gslStLine*,
		double angle,
		uint pnum);

	dtmFFeatDatumPlane(const dtmFFeatDatumPlane&);

	// Destuctor

	virtual ~dtmFFeatDatumPlane();

	// Operators 

	dtmFFeatDatumPlane& operator=(const dtmFFeatDatumPlane&);
	bool operator==(const dtmFFeatDatumPlane&) const;
	bool operator!=(const dtmFFeatDatumPlane&) const;

	// Member functions

	virtual ftrFeature* Copy() const;

	bool Regenerate(ftrFeatureList*);
	bool RegenerateFromFaceVertex(ftrFeatureList* fl);
	bool RegenerateFromPlaneOffset(ftrFeatureList* fl);
	bool RegenerateFromEdgeVertex(ftrFeatureList* fl);
	bool RegenerateFrom2Vert(ftrFeatureList* fl);
	bool RegenerateFromPrincPlane(ftrFeatureList* fl);
	bool RegenerateFrom3Point(ftrFeatureList* fl);
	bool RegenerateFromPointNormal(ftrFeatureList* fl);
	bool RegenerateFromPlaneRotation(ftrFeatureList* fl);

	virtual bool HasFixInSpaceParam(const ftrFeatureList& flist,
		const depGraph& idGraph) const;
	virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

	// Descriptions
	virtual QString GetDescription() const;
	virtual QString GetSpecDescription() const;

	virtual dtuDatumType GetType()const { return dtu_DATUMPLANE; }

	dtmFDtmplType GetMethod() const; // Get & Set method or creation

	// Messaging/database interface

	virtual typTypeTag DynTypeId() const;

	static typTypeTag TypeId();


	dtmFFeatDatumPlane* DeepCopy() const
	{
		return (dtmFFeatDatumPlane*)(this->dtmFFeatDatum::DeepCopy());
	}
	// Variables. MUST be declared const since they're public
protected:

private:

	dtmFDtmplType type;		// 472, 118 dtuDatum ftrPlane Choice

	dtmFPrincipalPlaneEnm princplane; // 476, 119 Principle plane choice.

	gslPlane* planeptr; // 480, 60
	gslStLine* lineptr; // 488, 61
	gslDot* dot1; // 496, 62
	gslDot* dot2; // 504, 63
	gslDot* dot3; // 512, 64

	// Initialize Refs
	void InitializeData();

	void SetMethod(dtmFDtmplType);


public:

	// Messaging/Database interface
	dtmFFeatDatumPlane(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:

	clsUid mClsUid;
};

typedef omuPrimEnum<dtmFDtmplType, 1> dtmFDtmplTypeConst;

#endif // #ifdef dtmFFeatDatumPlane_h