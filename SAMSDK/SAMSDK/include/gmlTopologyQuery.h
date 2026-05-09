/* -*- mode: c++ -*- */
#ifndef gmlTopologyQuery_h
#define gmlTopologyQuery_h

//
// Includes
//

class omiBlkBitVect;
class gmlGeometricModel;

// Begin local includes
#include <gmlCompType.h>

class gmlTopologyQuery
{
public:
    gmlTopologyQuery(const gmlGeometricModel* geom)
        : gm(geom)
    {

    }

    virtual ~gmlTopologyQuery();

    // Cell query
    void CellFaces(uint cellId, omiBlkBitVect& faces) const;
    void CellEdges(uint cellId, omiBlkBitVect& edges) const;
    void CellVertices(uint cellId, omiBlkBitVect& verts) const;
    void CellFaces(const omiBlkBitVect& cells, omiBlkBitVect& faces)const;
    void CellEdges(const omiBlkBitVect& cells, omiBlkBitVect& edges)const;
    void CellVertices(const omiBlkBitVect& cells, omiBlkBitVect& verts)const;

    // face query
    void FaceCells(uint faceId, omiBlkBitVect& cells) const;
    void FaceEdges(uint faceId, omiBlkBitVect& edges) const;
    void FaceVertices(uint faceId, omiBlkBitVect& verts) const;
    void FaceEdges(const omiBlkBitVect& faces, omiBlkBitVect& edges)const;
    void FaceVertices(const omiBlkBitVect& faces, omiBlkBitVect& verts)const;

    // edge query
    void CoedgeVertices(uint coedgeId, omiBlkBitVect& verts) const;
    void CoedgeFaces(uint coedgeId, omiBlkBitVect& faces) const;
    void EdgeVertices(uint edgeId, omiBlkBitVect& verts) const;
    void EdgeVertices(const omiBlkBitVect& edges, omiBlkBitVect& verts)const;

    void EdgeCoedges(uint edgeId, omiBlkBitVect& coedges) const;
    void EdgeCoedges(const omiBlkBitVect& edges, omiBlkBitVect& coedges) const;
    void CoedgeEdges(const omiBlkBitVect& coedges, omiBlkBitVect& edges) const;

    //vertex query
    void VertexEdges(uint vertexId, omiBlkBitVect& edges) const;

    void GetFeatureComponents(
        unsigned int ref_feat_id,
        unsigned int ref_context,
        gmlCompType type,
        omiBlkBitVect& components
    );

private:
    const gmlGeometricModel* gm; // 0, 0
};

#endif  // #ifdef gmlTopologyQuery_h
