/* -*- mode: c++ -*- */
#ifndef dtmFFeatDatum_h
#define dtmFFeatDatum_h

//
// Includes
//


// Begin local includes

#include <ftrFeature.h>
#include <gslVector.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <dtuDatumEnums.h>
#include <clsUid.h>

class gslStLine;

//
// Constants
//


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

class dtmFFeatDatum : public ftrFeature
{
public:
	// Constructors
	dtmFFeatDatum(
		ftrFeatureList*,
		uint pnum = 0
	);

	dtmFFeatDatum& operator=(const dtmFFeatDatum& obj);
	virtual ~dtmFFeatDatum();

	// Member functions

	virtual bool Regenerate(ftrFeatureList*) = 0;

	virtual void PreDelete(
		bool deleteFromIntermediateGMs,
		bool deletingAllFeatures
	);

	virtual void Suppress(bool usersupp = true);

	bool IsDetachable() const { return true; }

	void RemoveAttr(bool deleteFromIntermediateGMs);

	virtual bool OK() const; // is feature sanity OK?

	virtual int GetEditedInstance(bool geometrychange)const;
	uint PageNum() { return pagenum; }

	// Descriptions
	virtual QString GetDescription() const = 0;
	virtual QString GetSpecDescription() const = 0;

	virtual dtuDatumType GetType()const = 0;

	// Add Parents
	void AppendParents(const gslPlane*);
	void AppendParents(const gslStLine*);
	void AppendParents(const gslDot*);

	void UpdateTimeStamps();

	gslVector GetLineDirection(const gslStLine*)const;

	// Messaging/database interface

	virtual typTypeTag DynTypeId() const;

	static typTypeTag TypeId();


	dtmFFeatDatum* DeepCopy() const
	{
		return (dtmFFeatDatum*)(this->ftrFeature::DeepCopy());
	}

protected:

	bool ok; // 456 Feature Sanity
	uint pagenum; // 460, 115 PageNum

public:

	// Messaging/Database interface
	dtmFFeatDatum(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:

	clsUid mClsUid;
};

#include <ftrAccessor.h>
typedef ftrAccessor<dtmFFeatDatum>dtmFFeatDatumAC;

#endif // #ifdef dtmFFeatDatum_h