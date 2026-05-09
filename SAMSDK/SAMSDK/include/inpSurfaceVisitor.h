/*   -*- mode: c++ -*-   */
#ifndef inpSurfaceVisitor_h
#define inpSurfaceVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpSurfaceVisitor
//
// Description: 
//

// Includes

// Forward declarations

class inpCropDefinition;

// Begin local includes

#include <inpVisitor.h>
#include <inpElement.h>
#include <inpCoord.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>
#include <inpMInstancePartNameMap.h>

// Class definition

class inpSurfaceVisitor : public inpVisitor
{
public:

	inpSurfaceVisitor(const inpMSetMap& elsets, const inpMSetMap& nsets,
		const inpElementMap& elementMap,
		const inpCoordMap& coordMap);
	~inpSurfaceVisitor();

	const inpMSurfaceMap& ConstGetSurfaceMap() const { return surfaceMap; }

	void setInstancePartNames(const inpMInstancePartNameMap& names) {
		instancePartNames = names;
	}

	void SetImportedInstanceNames(const cowListString& names) {
		_importedInstanceNames = names;
	}
	void SetImportedSurfaces(const inpMSurfaceMap& surfaces) {
		_importedSurfaces = surfaces;
	}

protected:

	virtual void DefaultAction(inpKeyword&); // Nothing in this case

	virtual void VisitAnalyticalSurface(inpKeyword&) = 0;
	virtual void VisitSurfaceDefinition(inpKeyword&) = 0;
	virtual void VisitSurface(inpKeyword&);
	virtual void CreateInstanceLevelSurface(inpKeyword&);
	virtual void CreateCombinedInstanceLevelSurface(inpKeyword&);
	virtual inpMAssemblyInstanceSurface CreateAssemblyLevelSurface(
		inpKeyword&);

	void CreateCombinedAssemblyLevelSurface(inpKeyword&);

	static void Crop(inpMElementFaceIdSurface& surface,
		const QString& faceId,
		const cowListInt& ids,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);
	static void Crop(inpMElementFaceIdSurface& surface,
		const cowMapString2ListInt&,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);
	static void Crop(inpMPartInstanceSurface& surface,
		const inpMPartInstanceSurface&,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);
	static void Crop(inpMElementFaceIdSurface& surface,
		const inpMPartInstanceSurface&,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);

	static void Crop(inpMNodeAreaSurface& surface,
		const inpMNodeAreaList&,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);
	static void Crop(inpMNodeAreaSurface& surface,
		const inpMPartInstanceSurface&,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);
	static void Crop(inpMAnalyticalSurface&,
		const inpMPartInstanceSurface&,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);
	static void Crop(inpMAssemblyInstanceSurface&,
		const inpMAssemblyInstanceSurface&,
		const inpElementMap& elementMaps,
		const inpCoordMap& coordMaps,
		const inpCropDefinition& crop);
	static void Crop(inpMAssemblyInstanceSurface&,
		const QString& instanceName,
		const inpMPartInstanceSurface& surface,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);
	static void Crop(inpMAssemblyInstanceSurface&,
		const inpMNodeAreaSurface&,
		const inpMapInt2Coord& coordMap,
		const inpMapInt2Element& elementMap,
		const inpCropDefinition& crop);



	// Members

	inpMSetMap elsets;  // Currently defined element sets,176
	inpMSetMap nsets;  // Currently defined node sets,224
	inpElementMap elementMap; // Element connectivity,272
	inpCoordMap coordMap; // Nodal coordinates,304
	inpMSurfaceMap surfaceMap;//496
	bool isNodeBased; //toggle switch activated by *SURFACE,TYPE={ELEM,NODE},544
	inpMInstancePartNameMap instancePartNames;//552

	inpMSurfaceMap _importedSurfaces;//584
	cowListString _importedInstanceNames;//632
};

#endif /* inpSurfaceVisitor_h */
