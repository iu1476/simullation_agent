/* -*- mode: c++ -*- */
#ifndef fbdKFreeBody_h
#define fbdKFreeBody_h

//
// Begin Local Includes
//

#include <g3dPoint.h>
#include <omiBlkBitVect.h>
#include <omuPrimTuple.h>
#include <odmBaseDefs.h>
#include <fbdCEnums.h>
#include <odpCEnums.h> 
// Forward declarations

class expLeaf;
class omiBlkBitVect;
class bmeFEMListSet;
class bmeFEMElemList;

//
// SECTION: Class definition
//

class fbdKFreeBody
{
public:
	// Constructors
	fbdKFreeBody();

	fbdKFreeBody(const QString& name,
		fbdCCreateMethodEnm,
		const expLeaf* elem,
		const expLeaf* node,
		fbdCSummationLocationEnm);

	fbdKFreeBody(const QString& name,
		fbdCCreateMethodEnm,
		const expLeaf* surface,
		fbdCSummationLocationEnm);

	fbdKFreeBody(const fbdKFreeBody&);
	~fbdKFreeBody();

	fbdKFreeBody* Copy() const;

	bool operator== (const fbdKFreeBody& cp) const;
	bool operator!= (const fbdKFreeBody& cp) const { return !(*this == cp); }

	void SetFreeBodyName(const QString& name) { freeBodyName = name; }

	// Access methods
	const QString& FreeBodyName() const { return freeBodyName; }
	fbdCSummationLocationEnm SummationLocation() const { return summationLoc; }
	const g3dPoint& SummationPoint() const { return summationPoint; }
	fbdCComponentResolutionEnm ComponentResolution() const { return componentResolution; }
	odpCCsysTypeEnm CsysType() const { return csysType; }
	const QString& CsysName() const { return csysName; }
	int GetNumMeshes() const {
		return numMeshes;
	}
	omiBlkBitVect MeshIndices() const { return meshIndices; }
	omiBlkBitVect Elements(int meshIndex) const;
	omiBlkBitVect Nodes(int meshIndex) const;

	void SetSummationPoint(const g3dPoint& pt) {
		summationPoint = pt;
	}
	void SetComponentResolution(fbdCComponentResolutionEnm val) {
		componentResolution = val;
	}
	void SetCsysName(odpCCsysTypeEnm type, const QString& name)
	{
		csysType = type;
		csysName = name;
	}

private:
	int NumMeshesInCurrentModel() const;
	void DigestElementPicks(const expLeaf*);
	void DigestNodePicks(const expLeaf*);
	void DigestElementLabels(const expLeaf*);
	void DigestNodeLabels(const expLeaf*);
	void DigestElementDG(const expLeaf*);
	void DigestNodeDG(const expLeaf*);
	void DigestElementSets(const expLeaf*);
	void DigestNodeSets(const expLeaf*);
	void DigestSurfaceSets(const expLeaf*);
	void DigestSurfacePick(const expLeaf*);
	void DigestEdgePick(const expLeaf*);
	void DigestFaceDG(const expLeaf*);

	// Members
	QString freeBodyName;
	fbdCSummationLocationEnm summationLoc;
	g3dPoint summationPoint;
	fbdCComponentResolutionEnm componentResolution;
	odpCCsysTypeEnm csysType;
	QString csysName;

	omiBlkBitVect meshIndices;
	omiBlkBitVect* elementsPtr;
	omiBlkBitVect* nodesPtr;
	int numMeshes;
};


#endif // #ifdef fbdKFreeBody_h