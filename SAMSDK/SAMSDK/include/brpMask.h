#ifndef brpMask_h
#define brpMask_h

// Class brpMask is used internally by brpPDO.

// Begin local includes
#include <utlBtreeInt2Int.h>
#include <brpHitRecord.h>

// End local includes

class brpBody;

class brpMask
{
public:
    brpMask(const brpBody*);
    ~brpMask();

    brpMask(const brpMask&);
    brpMask& operator=(const brpMask&);

    ////////////////////////////////
    // Get and set methods for flags.

    uint GetVertex(uint id) const;
    uint GetEdge(uint id) const;
    uint GetFace(uint id) const;
    uint GetCell(uint id) const;
    uint GetSoftVertex(uint id) const; // Virtual Topology
    uint GetSoftEdge(uint id) const;
    uint GetComp(brpHitRecord::brpCType, uint id,
        bool is_ignored_gc = false) const; // Generic - gets any gml comp type

    uint GetRefPoint() const;


    void SetVertex(uint id, uint = 0);
    void SetEdge(uint id, uint = 0);
    void SetFace(uint id, uint = 0);
    void SetCell(uint id, uint = 0);
    void SetRefPoint(uint = 0);
    void SetSoftVertex(uint id, uint = 0); // Virtual Topology
    void SetSoftEdge(uint id, uint = 0);

    void ClearAll();

private:

    friend class brpPDO;

    utlBtreeInt2Int vertices;    // 0 vertices[id-1] is value of that vertex.
    utlBtreeInt2Int edges; // 16
    utlBtreeInt2Int faces; // 32
    utlBtreeInt2Int cells; // 48

    // Components removed from display by virtual topology operations
    utlBtreeInt2Int soft_vertices; // 64
    utlBtreeInt2Int soft_edges; // 80

    uint num_refPoints; // 96, 12
    uint* refPoints; // 104, 13

    bool copy; // 112 Am I a copy, or do I own my data?

};


#endif /* brpMask_h */