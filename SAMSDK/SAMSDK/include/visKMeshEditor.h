/* -*- mode: c++ -*- */
#ifndef visKMeshEditor_h
#define visKMeshEditor_h

// Begin local includes

#include <gdyCompositeEditor.h>
#include <gdyCompositeHit.h>

#include <omuObjVarray.h>
#include <omuObjTable.h>

#include <odiKBaseInstanceShortcut.h>

// Forward Declarations

class gdyCompositeHitSet;
class gdySingleCompHit;
class bmgHitRecord;
class bmeMesh;
class bmeFEMList;
class bmeFEMFaceList;
class bmeFEMEdgeList;
class visKSceneControl;
class visKMeshPDO;
class shpShape;

// Instantiators for the typed versions of omuVarrayPtr and omuTablePtr
typedef omuObjVarray<visKMeshPDO> visKMeshPDOVarray;
typedef omuObjTable<visKMeshPDOVarray> visKMeshPDOTable;

class visKMeshEditor : public gdyCompositeEditor
{
public:

	// Constructor, destructor
	visKMeshEditor(visKSceneControl*);
	virtual ~visKMeshEditor();

	// Type access
	const omuAtom& Type() const { return type_atom; }

	virtual gdyHitRecType HitRecType()const;

	// Methods called from gdyEditor
	virtual void LoadPage(uint,
		const gdyDisplayRep& r,
		g3dSphere* extent_out);
	virtual void Unload();

	void UpdatePage();

	void SetPickableEdges(bmeFEMEdgeList& edges);
	bool SetFaceNormal(const bmeMesh* mesh,
		const shpShape*,
		unsigned int fcid,
		unsigned int edid,
		const int* elemConn,
		float* normal,
		float& normMag) const;

	// highlight stuff
	void HighlightMesh(uint,
		bool tf = true,
		uint level = 1);
	void HighlightFEMList(const bmeFEMList& lst,
		int pagenum,
		bool tf,
		uint level = 1);
	void HighlightHitSet(const gdyCompositeHitSet* hitset,
		bool tf,
		uint level = 1);

	// for picking
	virtual void HighlightHits(
		const gdyCompositeHitSet* hitset,
		bool tf,
		uint level = 1
	);
	virtual void Highlight(uint, gdrRenderer&) const;

	virtual void ClearHighlights(int level = -1);

	virtual void AppendHighlightedItems(gdyCompositeHitSet& selSet);

	// pick stuff
	void ASelect(uint, gdrASelector&);
	void DSelect(uint, gdrASelector&);

	///////////////////////////////////////////////////////////////////
	// Standard drawing routines: 
	void Sketch(uint, gdrRenderer&) const;
	void Draft(uint, gdrRenderer&) const;
	void Paint(uint, gdrRenderer&) const;

	void SetDrawAllNodes(bool flag) { draw_all_nodes = flag; }
	void SetHighlightAllNodes(bool flag) { highlight_all_nodes = flag; }

	bool GetDrawAllNodeStatus() const { return draw_all_nodes; }
	bool GetHighlightAllNodeStatus() const { return highlight_all_nodes; }

	void ExpandFeaturePick(double angle,
		const gdySingleCompHit& single_pick,
		gdyCompHitType hit_type,
		gdyCompositeHitSet& expanded_picks);
	void InputPickToFeatureFaces(double angle,
		bool internal_flag,
		bool external_flag,
		const gdyCompositeHit& comphit,
		gdyCompositeHitSet& expanded_pick);

	void SetGhost(bool val) { ghost = val; }

	void FindNeighbors(const gdyCompositeHitSet* hitset);

	void SetEdgeFaceHilite(bool tf) { m_edgeFaceHilite = tf; }
	bool GetEdgeFaceHilite() const { return m_edgeFaceHilite; }

private:
	void CreatePDOs(uint pagenum,
		const gdyDisplayRep& rep,
		g3dSphere* extent_out);
	void CreatePDOs(uint pageId);

	void AddPDO(uint pagenum, visKMeshPDO* pdo);

	const bmeMesh* GetMesh(uint pagenum) const;
	void GetPDOFaceList(uint pagenum,
		bmeFEMFaceList&) const;

	void DisplayText(gdrRenderer& renderer) const;

	void HighlightPartInstHits(const gdyCompositeHit* hits,
		bool tf,
		uint level);
	void HighlightCsysHits(const gdyCompositeHit* hits,
		bool tf,
		uint level);
	void HighlightSetHits(const gdyCompositeHit* hits,
		bool tf,
		uint level);

	omuAtom type_atom; // 1544

	bool draw_all_nodes; // 1548
	bool highlight_all_nodes; // 1549
	bool m_edgeFaceHilite; // 1550
	bool ghost; // 1560
	visKSceneControl* control; // 1552, 194
	visKMeshPDOTable pdo_table; // 1568
};

#endif /* visKMeshEditor_h */