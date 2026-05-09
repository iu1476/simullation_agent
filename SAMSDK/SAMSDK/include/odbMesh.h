/* -*- mode: c++ -*- */
#ifndef odbMesh_h
#define odbMesh_h

// Begin local includes
#include <odbTypes.h>
#include <odbElement.h>
#include <odbNode.h>
#include <odbSectionCategory.h>
#include <cowArrayCOW.h>

// Forward Declarations
class ddbMesh;
COWCOW_DECL(ddbMesh);
class ddbElementClass;
class bmeElementClass;
class odiKMesh;
class ddbScopedNodeData;
COWCOW_DECL(ddbScopedNodeData);
class utiCoordCont3D;
struct odiKSubsetStruct;
COWLIST_DECL(odiKSubsetStruct, odiKSubsetStructList);
typedef odiKSubsetStructList ddbSubsetStructList;

class odbMesh
{
public:
	odbNode node(uint index) const;
	odbNode getNodeFromLabel(int label) const;

	odbElement element(uint index) const { return getElement(index, true); }
	odbElement getElementFromLabel(int label) const;
	bool isAssemblyMesh() const { return m_isAssemblyMesh; }

private:
	ddbMeshCOW m_mesh; // 0
	QString m_name; // 16

	// the following members are added to improve the access performance
	mutable int m_classIndex; // 32, 8
	mutable int m_searched; // 36, 9
	mutable int m_numElements; // 40, 10
	mutable int m_numElsInClass; // 44, 11
	mutable int m_NumNodes; // 48, 12
	mutable int m_elementIndex; // 52, 13

	// the following members are added for fast element access since they are the same for
	// same element class
	int MeshIndex; // 56, 14
	int numNodesPerElement; // 60, 15
	const int* userLabelArray; // 64, 8
	const int* connectivityArray; // 72, 9
	QString elementType; // 80
	odbSectionCategory sectionCategory; // 96
	odbEnum::odbElementGeometryClass geometry; // 160, 40
	int numIntegrationPointsPerElement; // 164, 41
	utiCoordCont3D* coordCont; // 168, 21
	cowListInt userNodeLabels; // 176
	ddbScopedNodeDataCOW nodeDataScoped; // 208
	bool m_isAssemblyMesh; // 224

	void updateElementInformation(const bmeElementClass& elClass,
		const odiKMesh& mesh) const;
	void CheckHasMesh() const;

public: // undocumented and unsupported
	odbMesh();
	odbMesh(const QString& name);
	odbMesh(const ddbMesh&, const QString& name, const bool assemblyMesh);

	// nodes
	inline int numNodes() const { return m_NumNodes; };
	int getNodeIndexFromLabel(int nodeLabel) const;

	// elements
	int numElements(bool internal = false) const;
	odbElement getElementFromElementClassData(int classIndex,
		int elementIndexInClass) const;
	int getElementIndexFromLabel(int elementLabel) const;
	int getLabelFromElementIndex(int index) const;
	ddbElementClass getElementClassFromLabel(int elementLabel) const;
	odbElement getElement(uint index, bool internal = false) const;
	QString getNodeSetNameFromSetIndex(int setIndex) const;

	void resetCounters() const;
	inline bool isEmpty() const { return m_mesh.IsNull(); };
	void ElIndexForIntEl(int classIndex,
		int intElNo,
		int& elClassIndex,
		int& elIndexInClass,
		int& elIndexInMesh);
	odbSequenceInt ConnIndicesForEl(int classIndex,
		int intElMeshIndex);

	// 
	QString name() const;
	ddbMesh mesh() const;

	bool IsSetNameTaken(const QString& name) const;

	// edit mesh
	void addNodes(
		const odbSequenceInt& labels,
		const odbSequenceSequenceFloat& coor,
		const QString& setName = ""
	);

	void addElements(
		const odbSequenceInt& labels,
		const odbSequenceSequenceInt& connect,
		const QString& elType,
		const QString& setName = "",
		const odbSectionCategory& sectionCategory =
		odbSectionCategory()
	);
};

COWARRAYCOW_DECL(odbMesh);

#endif // #ifndef odbMesh_h
