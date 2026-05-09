/* -*- mode: c++ -*- */
#ifndef gslPlane_h
#define gslPlane_h

//
// Includes
//


// Begin local includes

#include <gslPersistentVector.h>
#include <typTypeTag.h>
/*todo
#include <idb_Utils.h>
*/
#include <clsxp1DArrayListUint.h>
#include <cowCOW.h>
#include <cowMapUint2Uint.h>
#include <omuPrimEnum.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <omuxoObjVarray.h>

class gslPlane;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//
// Method types
enum gslDirMethod {
	gslFROM_POINT_VECTOR,
	gslFROM_FACE,
	gslFROM_DATUM_PLANE,
	gslFROM_ELEM_FACE,
	gslPLANE_INVALID
};

//
// Define a COW that can be used to hold gslPlanes. Since this is a base
// class it must be a cowVirtual.
//

COWCOW2_DECL(gslPlane, cowVirtual);

//
// Class definition
//

class gslPlane
{
public:
	// Constructors, Destructor

	gslPlane(const gslPoint&, const gslVector&); // gslFROM_POINT_VECTOR method
	gslPlane();			// Default added as dummy ( for Datums )

	virtual ~gslPlane();

	// Copy 
	virtual gslPlane* Copy() const;

	// Member functions

	virtual bool Regenerate(const ftrFeatureList*);

	virtual int OwnerFeatID() const;
	virtual void SetOwnerFeatID(const int);

	const gslVector& Direction() const;
	const gslPoint& PointOn() const;

	bool IsParallel(const gslPlane& plane) const;
	double GetDistance(const gslPlane& plane) const;
	bool IsOn(const gslPlane& plane) const;

	// The 'Centroid' is used as origin for sketch in derived classes
	virtual gslPoint Centroid() const;
	virtual void ResetCentroid(const gslPoint&,
		const ftrFeatureList*) {
	}

	uint NmrParents() const { return parent_ids.Length(); }
	uint GetNthParentId(int i) const { return parent_ids.ConstGet(i); }
	virtual uint GetParentInstId() const { return 0; };
	virtual void* CreateHitRecord(const ftrFeatureList* flist)const { return 0; }

	// Messaging/database interface

	virtual typTypeTag DynTypeId() const;

	static typTypeTag TypeId();


	gslPlane* DeepCopy() const
	{
		return 0;
		/* todo
		return (gslPlane*)DDB_DeepCopyPtr(this, DynTypeId());
		*/
	}


	// Variables. MUST be declared const since they're public

	// Temporarily all members have been made protected. But they should
	// be actually private with methods to access. -Pramod 10/25/95
protected:
	bool _ok; // 8
	gslPoint _point; // 16
	gslPersistentVector _normal; // 56
	gslDirMethod _method; // 104, 26
	bool _flip; // 108
	clsxp1DArrayListUint parent_ids; // 112, 28 To store parent ids
	int owner_feat_id; // 160, 40

public:
	// Messaging/Database interface
	static void CowDtor(clsIntCOW*);
	gslPlane(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:
	clsUid m_ClsUid; // 168
};

OMUxoOBJVARRAY_DECL(gslPlane, gslPlaneArray);
typedef omuPrimEnum<gslDirMethod, 1> gslDirMethodConst;


#endif // #ifdef gslPlane_h