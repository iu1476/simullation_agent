/* -*- mode: c++ -*- */
#ifndef mgcAssemblyFamily_h
#define mgcAssemblyFamily_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes

#include <omuVarrayInt.h>
#include <gmlInstanceGC.h>
#include <mgtMeshPart.h>

//
// Constants
//

//
// Class definition
//
class ftrPrimaryObject;
class gmlGeometricComponent;
class gmlGeometricModel;
class mgcPartFamily;

class mgcAssemblyFamily
{
public:

	//    mgcAssemblyFamily();
	mgcAssemblyFamily(const ftrPrimaryObject*,  // The assembly (or part)
		const gmlListInstanceGC&,
		bool make_family_meshable = false);

	mgcAssemblyFamily(const mgtMeshPartArray&,  // array of part instances
		bool make_family_meshable = false);

	mgcAssemblyFamily(const mgcAssemblyFamily& af);

	~mgcAssemblyFamily();

	// The IsAllMeshable test just checks the meshability of the GCs
	// i.e. true if all have mesh regions o/w false
	bool IsAllGeomMeshable() const;

	bool IsAllElemMeshable() const;

	// Returns TRUE if all regions are valid for Eulerian analysis,
	// i.e. are assigned Hex topology.
	bool IsAllEulerianMeshable() const;

	// not exactly operator=, only test whther the same domain
	bool SameFamily(const mgcAssemblyFamily&) const;

	// The nonmeshable GC's are the ones for highlighting in Orange.

	void GetGeomNonMeshableGCs(gmlListInstanceGC&) const;

	void GetElemNonMeshableGCs(gmlListInstanceGC&) const;

	// Returns the list of GCs that are invalid for Eulerian analysis
	// i.e. are assigned non-hex topology, while the respective part
	// is assigned Eulerian analysis type.
	void GetEulerianNonMeshableGCs(gmlListInstanceGC&) const;

	int NumPartFamilies() const;

	mgcPartFamily* GetPartFamily(int) const;

private:

	bool _nonmeshable_filtering;

	mgcPartFamily** _part_family_array;
	int _num_part_families;

	// operators - not implemented
	mgcAssemblyFamily& operator=(const mgcAssemblyFamily&);
	bool operator==(const mgcAssemblyFamily&) const;
	bool operator!=(const mgcAssemblyFamily&) const;

};



class mgcPartFamily
{
public:


	// In the following Ctor, each GC has to belong to the same part/instance.
	mgcPartFamily(const ftrPrimaryObject*,   // The assembly or part
		const gmlListInstanceGC&,
		bool make_family_meshable = false);

	mgcPartFamily(const mgtMeshPart&,
		bool make_family_meshable = false);

	mgcPartFamily(const mgcPartFamily& pf);

	~mgcPartFamily();

	const mgtMeshPart& GetParentPart() const;

	bool IsAllGeomMeshable() const;

	bool IsAllElemMeshable() const;

	// Returns TRUE if all GCs are valid for Eulerian analysis,
	// i.e. are assigned Hex topology.
	bool IsAllEulerianMeshable() const;

	bool PartMeshable() const { return partMeshable; }

	int GetPartInstId() const { return _part.InstanceID(); }

	void GetGeomNonMeshableGCs(gmlListInstanceGC&) const;

	void GetElemNonMeshableGCs(gmlListInstanceGC&) const;

	// Returns the list of GCs which are invalid for Eulerian analysis,
	// i.e. are assigned non-hex topology.
	void GetEulerianNonMeshableGCs(gmlListInstanceGC&) const;

	void GetGCsInPartFamily(gmlListInstanceGC&) const;

	void GetGMPrimaryGCs(const gmlGeometricModel*,
		int pi_id,
		gmlListInstanceGC& primary_gcs) const;


	bool IsMixHexTet() const { return isMixHexTet; }
	bool OverConstrSeeds() const { return overConstrSeeds; }
	void SetOverConstrSeeds(bool flag) { overConstrSeeds = flag; }

	void GetActiveCells(gmlListInstanceGC& active_cells)const;

	bool ActivePart() const { return activePart; }
	const gmlGeometricModel* ActiveGM() const { return activeGM; }

	// not exactly operator=, only test whther the same domain
	bool SameFamily(const mgcPartFamily&) const;

private:

	void SetActiveGM();

	void SetMeshablePart();

	void SetMeshableGCs(const gmlListInstanceGC& this_gc_list);

	bool PassesMeshingPrechecks(gmlInstanceGC) const;
	bool PassesMeshingPrechecks(const gmlGeometricModel*) const;

	bool GCIsGeomMeshable(gmlInstanceGC) const;

	//
	// Data members
	//

	mgtMeshPart _part;

	// true if the whole part is active - i.e. it is not GC based
	bool activePart;

	const gmlGeometricModel* activeGM;

	gmlListInstanceGC _eulerian_nonmeshable_gcs;

	gmlListInstanceGC _geom_nonmeshable_gcs;

	gmlListInstanceGC _elem_nonmeshable_gcs;

	// true if the part is meshable -> this is intended to be used
	// when the part family contains the whole part
	bool partMeshable;

	// if the AssemblyFamily is constructed with make_family_meshable=true
	// the _active_gc_list contain only meshable gcs. Otherwise, it contains
	// all gcs
	gmlListInstanceGC _active_gc_list;

	// true if the part contains meshable regions of mix type (hex/tet)
	bool isMixHexTet;

	// true if the part is seeded with over-constraint seeds
	bool overConstrSeeds;

	// operators - not implemented
	mgcAssemblyFamily& operator=(const mgcAssemblyFamily&);
	bool operator==(const mgcAssemblyFamily&) const;
	bool operator!=(const mgcAssemblyFamily&) const;
};

#endif  // #ifdef mgcAssemblyFamily_h