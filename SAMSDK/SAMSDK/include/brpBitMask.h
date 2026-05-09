/* -*- mode: c++ -*- */
#ifndef brpBitMask_h
#define brpBitMask_h

// Class brpBitMask is used internally by brpPDO.
// stores 5 boolean arrays for vertices, edges, faces, cells, and refpoints
// has Get and Set methods for each entity

// Begin local includes
#include <omiTypes.h>
#include <omiBlkBitVect.h>

// End local includes

class brpBody;

class brpBitMask
{
public:
	brpBitMask(const brpBody*);
	~brpBitMask();

	////////////////////////////////
	// Get and set methods for flags.

	bool GetVertex(uint id) const;
	bool GetEdge(uint id) const;
	bool GetFace(uint id) const;
	bool GetCell(uint id) const;
	bool GetRefPoint() const;
	bool GetSoftVertex(uint id) const;
	bool GetSoftEdge(uint id) const;
	bool GetPrimaryEdge(uint id) const;

	void SetVertex(uint id, bool tf = true);
	void SetEdge(uint id, bool tf, bool both);
	void SetFace(uint id, bool tf = true);
	void SetCell(uint id, bool tf = true);
	void SetRefPoint(bool tf = true);
	void SetSoftVertex(uint id, bool tf = true);
	void SetSoftEdge(uint id, bool tf = true);


	// The third parameter = true means only the id is actually user supplied
	// and not a derivative of a face or cell. If this value is false, the item
	// is a derivative item and so primaryEdges will not be updated.
	// In short, if true, both edges and primaryEdges will be updated.




	void ClearAll();

private:

	friend class brpPDO;

	void SetPrimaryEdge(uint id, bool val);
	// Treat edges as having all edges, i.e., both user supplied and derivative
	// edges as a consequence of face/cell highlight.
	// primaryEdges has only user supplied edges not the set from faces/cells.
	omiBlkBitVect* vertices; // 0, 0
	omiBlkBitVect* edges; // 8, 1
	omiBlkBitVect* faces; // 16, 2
	omiBlkBitVect* cells; // 24, 3
	omiBlkBitVect* refPoints; // 32, 4
	omiBlkBitVect* softVertices; // 40, 5
	omiBlkBitVect* softEdges; // 48, 6
	omiBlkBitVect* primaryEdges; // 56, 7

	const brpBody* body; // 64, 8
};


#endif /* brpBitMask_h */