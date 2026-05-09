/* -*- mode: c++ -*- */
#ifndef dtmFFeatDatumCsys_h
#define dtmFFeatDatumCsys_h

//
// Includesm
//


// Begin local includes
#include <qglobal.h>

#include <dtmFFeatDatum.h>
#include <dtmFDatumEnums.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <omuPrimEnum.h>

#include <dtuDatumCsys.h>
#include <clsUid.h>

//
// Constants
//
// Method types
enum dtmFDtmCsysType
{
	dtmF_DTMCSYS_DEFAULT,
	dtmF_DTMCSYS_3_VTX,    // origin, x-point, xy-plane-point
	dtmF_DTMCSYS_ONE_VTX,
	dtmF_DTMCSYS_TWO_EDGES,
	dtmF_DTMCSYS_THREE_FACES,
	dtmF_DTMCSYS_3_VTX_Y,
	dtmF_DTMCSYS_3_VTX_Z
};

class gslPlane;
class gslStLine;
class gslDot;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Class definition
//

class dtmFFeatDatumCsys : public dtmFFeatDatum
{
public:
	// Constructors

	dtmFFeatDatumCsys(				// Default
		ftrFeatureList*,
		uint pnum,
		dtuDatumCsysType type);

	/// From Point and 2 directions
	dtmFFeatDatumCsys(
		ftrFeatureList*,
		const gslDot**, // upto 3 dots
		const gslStLine**, // upto 2 lines
		uint pnum,
		dtuDatumCsysType type,
		dtmFDtmCsysType method = dtmF_DTMCSYS_3_VTX
	);

	/// offset from csys
	dtmFFeatDatumCsys(
		ftrFeatureList*,
		const gslDot*,
		uint pnum,
		dtuDatumCsysType type,
		uint instId, // instance id from which the following csys came
		const dtuDatumCsys* csys
	);

	/// from 2 edges
	dtmFFeatDatumCsys(				// Two Edges
		ftrFeatureList*,
		const gslStLine**,
		uint pnum,
		dtuDatumCsysType type
	);

	dtmFFeatDatumCsys(const dtmFFeatDatumCsys&);

	// Destuctor

	virtual ~dtmFFeatDatumCsys();

	// Operators 
	dtmFFeatDatumCsys& operator=(const dtmFFeatDatumCsys&);
	bool operator==(const dtmFFeatDatumCsys&) const;
	bool operator!=(const dtmFFeatDatumCsys&) const;

	// Member functions

	virtual ftrFeature* Copy() const;

	bool Regenerate(ftrFeatureList*);
	bool RegenerateDefault(ftrFeatureList* fl);
	bool RegenerateFromVertex2Dir(ftrFeatureList* fl);
	bool RegenerateFromOneVertex(ftrFeatureList* fl);
	bool RegenerateFromTwoEdges(ftrFeatureList* fl);

	// Descriptions
	virtual QString GetDescription() const;
	virtual QString GetSpecDescription() const;

	virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

	virtual dtuDatumType GetType()const { return dtu_DATUMCSYS; }
	dtuDatumCsysType GetCsysType() const { return csysType; }

	dtmFDtmCsysType GetMethod() const; // Get & ftrSet method or creation

	// Messaging/database interface

	virtual typTypeTag DynTypeId() const;

	static typTypeTag TypeId();


	dtmFFeatDatumCsys* DeepCopy() const
	{
		return (dtmFFeatDatumCsys*)(this->dtmFFeatDatum::DeepCopy());
	}
	// Variables. MUST be declared const since they're public

protected:

private:

	dtmFDtmCsysType type;		// dtuDatum Csys Choice

	gslStLine* line[2];
	gslDot* dot[3];

	dtuDatumCsysType csysType; // Rect-Cyl-Sph

	// Reference cys
	uint csysId;
	uint instId;

	// Initialize Data
	void InitializeData();
	void SetMethod(dtmFDtmCsysType);

public:

	// Messaging/Database interface
	dtmFFeatDatumCsys(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:

	clsUid mClsUid;
	clsUid mDotClsUid;
	clsUid mDotClsUid2;
	clsUid mLineClsUid;
	clsUid mLineClsUid2;
};

typedef omuPrimEnum<dtmFDtmCsysType, 1> dtmFDtmCsysTypeConst;

#endif // #ifdef dtmFFeatDatumCsys_h