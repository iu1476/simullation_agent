/*   -*- mode: c++ -*-   */
#ifndef inpMPartMap_h
#define inpMPartMap_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: inpMPartMap
//
// Description:
//

// Includes

// Forward declarations
class aioistream;

// Begin local includes

#include <inpMIdMap.h>
#include <inpMInstancePartNameMap.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>

// Class definition

struct inpMLine
{
	int indent;
	int intWidth;
	int nameWidth;
	int Width;
	int indentNumber;
	int separatorWidth;

	inpMLine();
};

class inpMPartMap
{
public:

	inpMPartMap() {};  // needed in inpT_Flattener.C
	inpMPartMap(aioistream&);
	inpMPartMap(bool featureEnhanced,
		bool noRenumbering,
		bool printFlattenedFile,
		const inpMIdMap& nodes, const inpMIdMap& elements,
		const inpMSetMap& nsets, const inpMSetMap& elsets,
		const inpMSurfaceMap& surfaces,
		const QString& assemblyName,
		const inpMInstancePartNameMap& instancePartNames);

	// Insert/Remove nodes or elements

	void RemoveNodeOrElement(const int globalId,
		const QString& setTypeString);
	int InsertNode(const int globalId, const QString& instanceName);
	int InsertElement(const int globalId, const QString& instanceName);
	void InsertInstanceNodeSet(const QString& setName,
		const QString& instanceName,
		const int* nodes,
		const int numNodes = 1,
		const inpMSetTypeFlag setTypeFlag = INTERNAL,
		bool unsorted = false);
	void InsertInstanceElementSet(const QString& setName,
		const QString& instanceName,
		const int* elements,
		const int numElements = 1,
		const inpMSetTypeFlag setTypeFlag = INTERNAL);
	void InsertAssemblyNodeSet(const QString& setName,
		const QString& instanceName,
		const int* nodes,
		const int numNodes = 1,
		const inpMSetTypeFlag setTypeFlag = INTERNAL);
	void InsertAssemblyElementSet(const QString& setName,
		const QString& instanceName,
		const int* elements,
		const int numElements = 1,
		const inpMSetTypeFlag setTypeFlag = INTERNAL);
	void InsertSet(const QString& flattenedName,
		const QString& setTypeString,
		const QString& instanceName,
		const int nodeOrElem,
		const int step = 0,
		const inpMSetTypeFlag setTypeFlag = INTERNAL,
		bool unsorted = false,
		bool newSet = false);
	void ClearElsetIds(const QString& flatElsetName);
	void ClearNsetIds(const QString& flatNsetName);

	// Get surface, node, element maps

	const inpMSurfaceMap& ConstGetSurfaceMap() const { return surfaces; }
	const inpMSetMap& ConstGetNsets() const { return nsets; }
	const inpMSetMap& ConstGetElsets() const { return elsets; }
	inpMIdMap ConstGetNodeIdMap() const { return inpMIdMap(nodeMap); }
	inpMIdMap ConstGetElemIdMap() const { return inpMIdMap(elementMap); }
	const inpMInstanceIdMaps& ConstGetNodeMap() const { return nodeMap; }
	const inpMInstanceIdMaps& ConstGetElementMap() const { return elementMap; }

	// Get instance and local instance id given global id

	inpMStringIntPair ConstGetInstanceNodeIdPair(int globalId) const;
	inpMStringIntPair ConstGetInstanceElementIdPair(int globalId)const;

	// Get gobal id from instance name and local id

	int GlobalNodeId(const QString& instanceName,
		int instanceNodeId) const;
	int GlobalElementId(const QString& instanceName,
		int instanceElementId) const;

	// General part instance information

	bool IsPartMapRenumbered() const { return noRenumbering; }
	bool IsSurfacesMapEmpty() const;
	bool AreAllStepMapsEmpty() const;
	bool IsElementInstanceMember(const QString& instanceName,
		const int globalElementId) const;
	bool IsNodeInstanceMember(const QString& instanceName,
		const int globalNodeId) const;
	bool IsElementPartMapMember(const int globalElementId) const;
	bool IsNodePartMapMember(const int globalNodeId) const;
	bool IsNodePartMapMember(const QString& instanceName,
		const int localNodeId) const;
	int NumberInstances() const;
	cowListString Instances() const;
	cowListString Parts() const;
	QString GetPartFormingInstance(const QString& instanceName) const;
	inpMInstancePartNameMap ConstGetInstancePartNames() const {
		return instancePartNames;
	}


	// Part instance sets

	cowListString InstanceElsetNames(
		const QString& instanceName) const;
	cowListInt ConstGetInstanceElset(
		const QString& instanceName,
		const QString& setName) const;
	bool InstanceElsetIsPicked(
		const QString& instanceName,
		const QString& setName) const;
	cowListString InstanceNsetNames(
		const QString& instanceName) const;
	cowListInt ConstGetInstanceNset(
		const QString& instanceName,
		const QString& setName) const;
	bool InstanceNsetIsPicked(
		const QString& instanceName,
		const QString& setName) const;
	bool InstanceNsetIsUnsorted(
		const QString& instanceName,
		const QString& setName) const;
	bool IsMemberInstanceElset(const QString& instanceName,
		const QString& setName,
		const int globalId) const;
	bool IsMemberInstanceNset(const QString& instanceName,
		const QString& setName,
		const int globalId) const;
	void AddInstanceSurfaceFacet(const QString& instanceName,
		const QString& surfaceName,
		const QString& faceId,
		const int globalElemId);
	void RemoveInstanceSurfaceFacet(const QString& instanceName,
		const QString& surfaceName,
		const QString& faceId,
		const int globalElemId);
	void AddInstanceSurfaceNode(const QString& instanceName,
		const QString& surfaceName,
		const int globalNodeId,
		const double area);
	void RemoveInstanceSurfaceNode(const QString& instanceName,
		const QString& surfaceName,
		const int globalNodeId);
	void ClearInstanceSurface(const QString& instanceName,
		const QString& surfaceName);


	// Assembly name and sets

	QString ConstGetAssemblyName() const { return assemblyName; }
	cowListString AssemblyElsetNames() const;
	cowListInt ConstGetAssemblyElset(
		const QString& setName) const;
	bool AssemblyElsetIsPicked(
		const QString& setName) const;
	cowListString AssemblyNsetNames() const;
	cowListInt ConstGetAssemblyNset(
		const QString& setName) const;
	bool AssemblyNsetIsPicked(
		const QString& setName) const;
	bool AssemblyNsetIsUnsorted(
		const QString& setName) const;
	bool IsMemberAssemblyElset(const QString& setName,
		const QString& instanceName,
		const int globalId) const;
	bool IsMemberAssemblyNset(const QString& setName,
		const QString& instanceName,
		const int globalId) const;
	void AddAssemblySurfaceFacet(const QString& surfaceName,
		const QString& faceId,
		const int globalElemId);
	void RemoveAssemblySurfaceFacet(const QString& surfaceName,
		const QString& faceId,
		const int globalElemId);
	void AddAssemblySurfaceNode(const QString& surfaceName,
		const int globalNodeId,
		const double area);
	void RemoveAssemblySurfaceNode(const QString& surfaceName,
		const int globalNodeId);
	void ClearAssemblySurface(const QString& surfaceName);
	void InsertAssemblySurfacePartSurface(
		const QString& surfaceName,
		const QString& instanceName,
		const inpMPartInstanceSurface& partSurface);

	// Instances spanned by sets

	int NumberInstancesSpannedByAssemblyElset(
		const QString& setName) const;
	int NumberInstancesSpannedByAssemblyNset(
		const QString& setName) const;
	int NumberInstancesSpannedByAssemblySurface(
		const QString& setName) const;
	cowListString InstancesSpannedByAssemblyElset(
		const QString& setName) const;
	cowListString InstancesSpannedByAssemblyNset(
		const QString& setName) const;
	cowListString InstancesSpannedByAssemblySurface(
		const QString& surfName) const;

	// Set and surface name utilities

	void RemoveRedundantInternalSets();
	void RemoveRedundantInternalSets(const QString&);
	QString FlattenSetName(const cowListString&) const;
	QString FlattenSurfaceName(const cowListString&) const;
	QString GetInstanceSurfaceName(const QString& instanceName,
		const QString& flatSurfaceName) const;
	cowListString GetInstanceAndSurfaceNames(
		const QString& flatSurfaceName) const;
	cowListString GetInstanceAndSetNames(
		const inpMSetMap& sets,
		const QString& flattenedSetName) const;
	QString GetAssemblySurfaceName(
		const QString& flatSurfaceName) const;
	QString GetAssemblySetName(
		const inpMSetMap& sets,
		const QString& flattenedSetName) const;
	QString RemoveAssemblyName(const QString& flattenedName) const;
	inpMSetTypeFlag SetType(const QString& flatName,
		const QString& setTypeString) const;
	void Print(aioostream&) const;
	void PrintAssembly(aioostream&,
		const bool printSetMembers,
		const inpMLine& line,
		const bool printInternalFlag = false) const;
	void PrintSetIds(aioostream& output,
		const cowListInt& ids,
		const QString& membersLabel,
		const inpMLine& line,
		const int indent_text,
		const int indent_ids) const;
	void PrintInstanceSets(aioostream& output,
		const inpMSetMap& sets,
		const bool printSetMembers,
		const inpMLine& line,
		const QString& setLabel,
		const QString& membersLabel,
		const bool printInternalFlag = false) const;
	void PrintAssemblySets(aioostream& output,
		const inpMSetMap& sets,
		const bool printSetMembers,
		const inpMLine& line,
		const QString& setLabel,
		const QString& membersLabel,
		const bool printInternalFlag = false) const;
	void PrintSurfaceIds(aioostream& output,
		const cowListInt& ids,
		const inpMLine& line,
		const int indentation) const;
	void PrintInstanceSurfaces(aioostream& output,
		const inpMSurfaceMap& surfaceMap,
		const bool printSetMembers,
		const inpMLine& line,
		const bool printInternalFlag = false) const;
	void PrintAssemblySurfaces(aioostream& output,
		const inpMSurfaceMap& surfaceMap,
		const bool printSetMembers,
		const inpMLine& line,
		const bool printInternalFlag = false) const;
	void PrintGlobal2Local(aioostream&,
		const inpMLine& line) const;
	void PrintLocal2Global(aioostream&,
		const inpMLine& line) const;
	void PrintModuleData(aioostream&,
		const bool printAssembly = true,
		const bool printGlobal2Local = true,
		const bool printLocal2Global = true,
		const bool printSetMembers = true,
		const bool printInternalFlag = false) const;

	// Basic information

	bool FeatureEnhanced() const { return featureEnhanced; }
	bool IsRenumbered() const { return !noRenumbering; }
	bool IsFlattenedFilePrinted() const { return printFlattenedFile; }

private:

	// Common code for looking up instance and id pair and 
	// inserting nodes or elements

	inpMStringIntPair ConstGetInstanceIdPair(const inpMInstanceIdMaps&,
		int globalId) const;
	int GlobalId(const inpMInstanceIdMaps&,
		const QString& instanceName,
		int id) const;
	int InsertNodeOrElement(const int globalId,
		const QString& instanceName,
		inpMInstanceIdMaps& map);
	void InsertInstanceSet(inpMSetMap& sets,
		const QString& setName,
		const QString& instanceName,
		const int* setMembers,
		const int numMembers = 1,
		const inpMSetTypeFlag setTypeFlag = INTERNAL,
		bool unsorted = false);
	void InsertAssemblySet(inpMSetMap& sets,
		const QString& setName,
		const QString& instanceName,
		const int* setMembers,
		const int numMembers = 1,
		const inpMSetTypeFlag setTypeFlag = INTERNAL,
		bool unsorted = false);
	void InsertAssemblySet(inpMSetMap& sets,
		const QString& setName,
		const int* setMembers,
		const int numMembers = 1,
		const inpMSetTypeFlag setTypeFlag = INTERNAL,
		bool unsorted = false);
	bool IsPartMapMember(const inpMInstanceIdMaps& map,
		const int globalId) const;
	bool IsPartMapMember(const inpMInstanceIdMaps& map,
		const QString& instanceName,
		const int localId) const;
	bool IsInstanceMember(const inpMInstanceIdMaps& map,
		const QString& instanceName,
		const int globalId) const;
	bool IsMemberInstanceSet(const inpMSetMap& set,
		const QString& instanceName,
		const QString& setName,
		const int globalId) const;
	bool IsMemberAssemblySet(const inpMSetMap& set,
		const QString& setName,
		const QString& instanceName,
		const int globalId) const;
	cowListString InstanceSetNames(const QString& instanceName,
		const inpMSetMap& sets) const;
	cowListString AssemblySetNames(const inpMSetMap& sets) const;
	void ClearInstanceSetIds(inpMSetMap& sets,
		const QString& instanceName,
		const QString& setName);
	void ClearAssemblySetIds(inpMSetMap& sets,
		const QString& setName);

	// members

	bool featureEnhanced;     // Contains assemblies and part instances flag
	bool noRenumbering;
	bool printFlattenedFile;
	QString assemblyName;
	inpMInstanceIdMaps nodeMap;
	inpMInstanceIdMaps elementMap;
	inpMSetMap nsets;
	inpMSetMap elsets;
	inpMSurfaceMap surfaces;
	inpMInstancePartNameMap instancePartNames;
};

// Define class handler
COWCOW_DECL(inpMPartMap);

#endif // inpMPartMap_h
