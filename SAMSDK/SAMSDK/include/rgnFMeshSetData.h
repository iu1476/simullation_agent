#ifndef rgnFMeshSetData_h
#define rgnFMeshSetData_h

#include <cowCOW.h>
#include <cowListInt.h>
#include <cowMapInt2Int.h>
#include <cowMapInt2ListInt.h>
#include <cowMapInt2ArrayString.h>
#include <omuVarrayInt.h>
#include <rgnCSetType.h>
#include <rgnCSpaceDimBits.h>
#include <rgnFMeshSubsetArray.h>
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward Declarations
class aioostream;
class bmeMesh;
class bmeFEMElemList;
class bmeFEMNodeList;
class gdyCompositeHit;
class gdyCompositeHitSet;
class ftrFeatureList;
class rgnFSet;
class gmeMesh;
class gmeRegenerationData;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class rgnFMeshSetData
{

public:
	rgnFMeshSetData(const gdyCompositeHitSet&, rgnCDimBits dim = rgnC_THREE_DIM);
	rgnFMeshSetData(rgnCDimBits dim = rgnC_THREE_DIM);
	rgnFMeshSetData(const rgnFMeshSetData&);
	virtual ~rgnFMeshSetData();

	rgnFMeshSetData& operator=(const rgnFMeshSetData&);

public:
	virtual rgnFMeshSetData* Copy(const omiBlkBitVect&) const;
	virtual rgnFMeshSetData* Copy() const;

public:
	rgnFSet* Owner() const { return _owner;  }
	void SetOwner(rgnFSet* owner) { _owner = owner; }
	bool Regenerate(const ftrFeatureList*);

public:
	void UpdateTimeStamps();

public:
	void Add(const omuVarrayInt&);
	void Add(const gdyCompositeHitSet&);
	void Add(uint, bmeCType, gdySurfType, const omuVarrayInt&, bool);
	bool Add(const rgnFMeshSetData&);

	void AppendInstanceIds(cowListInt&) const;
	void ClearData();

	bool RemoveMeshEntities(uint instId);
	bool RemoveEntitiesAndUpdate(const omiBlkBitVect&, uint);
	void RemoveEntitiesAndUpdate(const gdyCompositeHit& compHit);
	bool RemoveEntitiesAndUpdate(uint, const bmeFEMElemList&, const bmeFEMNodeList&);

	bool MapInstanceIds(const cowMapInt2Int&);
	bool MapMeshIndices(uint, const cowListInt&, bool);
	bool MapMeshIndices(bmeCType, uint, const cowListInt&);
	bool ClearIndices(uint, const bmeFEMElemList&, const bmeFEMNodeList&);

	void MergeSimilarSubsets();
	void RemoveEmptySubsets();

	void UpdateByIndices(uint, uint, uint, const int*, const int* = 0);
	void UpdateByLabels(uint, const gmeMesh*, const gmeRegenerationData*, bool = false);
	bool UpdateSubsetByLabels(uint, const gmeMesh*, const gmeRegenerationData*, bool);


public:
	rgnCSetTypeBits GetSetTypeBits() const { return _setTypeBits;}
	rgnCDimBits Dim() const { return  _dim; }
	uint NumSubsets() const { return _subsets.Length(); }
	const rgnFMeshSubset& ConstSubset(uint) const;
	rgnFMeshSubset& Subset(uint);

public:
	bool ContainsNativeNodes() const;
	bool ContainsNativeMesh() const;
	bool ContainsNativeElements() const;

	///
	// Checks if the set contains nodes.
	//
	bool ContainsNodes() const
	{
		return _setTypeBits & rgnC_NODE_SET_TYPE;

	} // ContainsNodes

	///
	// Checks if the set contains elements.
	//
	bool ContainsElements() const
	{
		return _setTypeBits & rgnC_ELEMENT_SET_TYPE;

	} // ContainsElements

public:
	bool Unsorted() const;
	bool DoesMemberExist(uint, uint, const bmeMesh*) const;

	// Query element face ids filtered by surface type
	// For Part-level sets instanceId needs to be 
	// ftrPrimaryObject::DefaultInstId
	void GetMeshIds(cowListInt& elemIds,
		cowListInt& faceIds,
		int instanceId,
		bool userLabels,
		bmeCType filterType = BmeNone) const;
	// ******IMPORTANT*****
	// In the case of part-level sets, the passed in instance id
	// will be set on the returned instance map. In the case of
	// assembly-level sets the passed in instance id is used for 
	// comparison with the stored instance ids
	void GetMeshIds(cowMapInt2ListInt& idMap,
		cowMapInt2ArrayString* faceCodeMap,
		int instanceId,
		bool userLabels,
		bmeCType filterType = BmeNone) const;

	void GetNodeIdsFromElset(cowMapInt2ListInt& idMap,
		int instanceId,
		bool userLabels
		) const;

	// Query Functions
	int GetNumEntities() const;
	int GetNumElements() const;
	int GetNumNodes() const;
	void GetSetData(omuVarrayInt&) const;    // id

	void SetCompositeHits(gdyCompositeHitSet* comphitset,
		bmeCType filterType = BmeNone,
		bool getElemIdsForSurf = false,
		bool ignoreExcludedInst = false) const;

public:
	// Messaging/Database interface
	rgnFMeshSetData(const clsReadVisitor&);
	static void CowDtor(clsIntCOW*);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

public:
	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

public:
	virtual const QString IdMapSuffix() const;
	virtual void Print(aioostream&) const;          // print details

public:
	bool IsNonConformNodes() const;
	virtual bool IsSurfaceData() const;
	virtual void UpdateSetTypeBits();

	virtual rgnFMeshSetData* EmptyCopy() const;

	void PurgeNonExistentMembers();

public:
	void ClearSubsets();

protected:
	rgnFSet* _owner; // 8, 1
	rgnCDimBits _dim; // 16, 4
	rgnFMeshSubsetArray _subsets; // 24
	bool allMembersExist; // 112, 112
	rgnCSetTypeBits _setTypeBits; // 116, 29

private:
	clsUid m_ClsUid; // 120, 120
};

COWCOW2_DECL(rgnFMeshSetData, cowVirtual);

#endif