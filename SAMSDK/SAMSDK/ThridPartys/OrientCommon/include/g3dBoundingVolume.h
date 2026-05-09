#ifndef g3dBoundingVolume_h
#define g3dBoundingVolume_h

#include <assert.h>

// Begin Local Includes

#include <g3dPoint.h>

//
// Forward declarations
//

class g3dSphere;

class g3dBoundingVolume
{
public:
    g3dBoundingVolume();
    ~g3dBoundingVolume();

    void AllocateVertexes(uint uVertexCount);
    // Guarantee that at least uVertexCount vertexes are allocated
    // may thrown a memory exception
    void ReleaseVertexes();
    // Release all dynamically allocated vertexes

    void Reset();
    // Set to the default bounding volume
    void Rewind();
    // Set to the default bounding volume
    bool IsDefault() const;
    // Is the current volume the default bounding volume ?

    const g3dPoint& GetVertex(uint uVertexIdx) const;
    g3dPoint& Vertex(uint uVertexIdx);
    void SetVertex(uint uVertexIdx, const g3dPoint& newVertex);

    void SetToRectangleBox(g3dPoint pointLowestXYZ, g3dPoint pointHighestXYZ);
    // Set to a volume whose faces are parallel to the planes 
    // defined by the x, y and z axes.
    // This bounding box will have a non-empty volume (the method
    // grows it if necessary).

    void SetVertexes(const g3dPoint* pVertexes, uint uVertexCount);
    void AppendVertexes(const g3dPoint* pVertexes, uint uVertexCount);
    // This can invalidate return value from previous GetVertexes() calls
    void GetVertexes(g3dPoint** ppVertexes, uint* puVertexCount);
    // Get a pointer to the array of vertexes that define the
    // bounding volume and a count of the vertexes on that array.
    // Both values are returned onto variables allocated
    // by the caller.
    // THE CALLER SHOULD NOT ATTEMPT TO RELEASE THE MEMORY
    // HOLDING THE VERTEXES. 
    // We could have returned a pointer to const memory to avoid 
    // that but that would also restrict the possible usages.
    void GetVertexes(const g3dPoint** ppVertexes, uint* puVertexCount) const;
    // Same as above but prefered whenever the caller does 
    // not intent to modify the vertexes

    g3dPoint GetCenter() const;
    // Get the center of the bounding volume, i.e., the point
    // having coordinates at the mid points between the extreme
    // coordinates on each direction

    void GetExtent(g3dSphere&) const;
    // Get the extent of the bounding volume

private:

    void GetExtent(g3dSphere&, bool bComputeRadius) const;
    // Get the extent of the bounding volume

    g3dPoint* m_pVertexes; // 0
    // Pointer to the array of vertexes that define the 
    // bounding volume boundary
    uint  	m_uAllocatedVertexCount; // 8, 2
    // number of vertexes that m_pVertexes points to
    uint  	m_uVertexCount; // 12, 3
    // Number of vertexes in m_pVertexes that are part of
    // the bounding volume boundary
    g3dPoint	m_aPreAllocatedVertexes[8]; // 16
    // [Optimization]
    // Array of vertexes that is used in the special case
    // where there are less than 9 vertexes
    uint  	m_uPreAllocatedVertexCount; // 144, 36
    // Length of m_aPreAllocatedVertexes array
};


inline const g3dPoint& g3dBoundingVolume::GetVertex(uint uVertexIdx) const
{
    assert(uVertexIdx < m_uAllocatedVertexCount);
    return m_pVertexes[uVertexIdx];
}


inline g3dPoint& g3dBoundingVolume::Vertex(uint uVertexIdx)
{
    assert(uVertexIdx < m_uAllocatedVertexCount);
    return m_pVertexes[uVertexIdx];
}


inline void g3dBoundingVolume::SetVertex(uint uVertexIdx, const g3dPoint& newVertex)
{
    assert(uVertexIdx < m_uAllocatedVertexCount);
    m_pVertexes[uVertexIdx] = newVertex;
}


inline void g3dBoundingVolume::GetVertexes(
    g3dPoint** ppVertexes,
    uint* puVertexCount
)
{
    assert(ppVertexes && puVertexCount);

    *ppVertexes = m_pVertexes;
    *puVertexCount = m_uVertexCount;
}


inline void g3dBoundingVolume::GetVertexes(
    const g3dPoint** ppVertexes,
    uint* puVertexCount
) const
{
    assert(ppVertexes && puVertexCount);

    *ppVertexes = m_pVertexes;
    *puVertexCount = m_uVertexCount;
}

inline void g3dBoundingVolume::Rewind()
{
    m_uVertexCount = 0;
}

#endif