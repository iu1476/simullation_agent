/* -*- mode: c++ -*- */
#ifndef bmeEncodedEdge_h
#define bmeEncodedEdge_h

// Begin local includes

#include <qglobal.h>

class bmeMesh;

// bit offset for computation of persistent id
// first 2 bits (0-1) are for edge index
// next 3 bits (2-4) are for face index
// next 27 bits(5-31) for the element index
//
//
#define bme_ELEMENT_MASK 0x7FFFFFF
#define bme_FACE_MASK 0x7
#define bme_EDGE_MASK 0x3

#define bme_EDGE_OFFSET 0
#define bme_FACE_OFFSET 2
#define bme_ELEMENT_OFFSET 5

class bmeEncodedEdge
{
public:

    bmeEncodedEdge(uint encoded_id);
    bmeEncodedEdge(uint elemIndex, uint faceIndex, uint edgeIndex);


    ~bmeEncodedEdge() {};

    uint ElementIndex() const;
    uint FaceIndex() const;
    uint EdgeIndex() const;

    uint Id() const { return encodedId; }

    // how many different surface types can be supported on this edge?
    int NumSurfaces(const bmeMesh& mesh) const;

    bool Is3DShellEdge(const bmeMesh& mesh) const;

    bool  HasBeam(const bmeMesh& mesh) const;

private:
    uint encodedId;
};



#endif // #ifndef bmeEncodedEdge_h