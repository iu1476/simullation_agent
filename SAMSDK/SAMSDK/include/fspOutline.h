// -*- Mode: C++ -*-
#ifndef fspOutline_h
#define fspOutline_h
// Begin local includes
#include <cowCountedHld.h>
#include <cowBtree.h>

class fspOutline
{
public:

    // Creates an outline from the given contours. This object
    // takes ownership of the given arrays. They will be deleted
    // with the delete [] operator !
    fspOutline(uint numContours, uint numVertices, const uint* lengths, const float* vertices);

    // Destructor.
    virtual ~fspOutline();

    // Sets the offset aka advance
    void SetOffset(float deltax, float deltay);

    // Returns the X offset to the next glyph.
    float GetDX() const { return m_OffsetX; }

    // Returns the Y offset to the next glyph.
    float GetDY() const { return m_OffsetY; }

    // Returns the ascent of this outline.
    float GetAscent() const { return m_Ascent; }

    // Returns the descent of this outline.
    float GetDescent() const { return m_Descent; }

    // Retrieves contour data for this outline.
    // Returns the horizontal advance for this outline.
    float GetContours(
        uint* numContours,      // OUT: Number of contours
        uint* numVertices,      // OUT: Number of vertices
        const uint** lengths,   // OUT: Length of each contour
        const float** vertices  // OUT: Concatenated vertices of contours
    ) const;

    // Generates the triangulation for this outline.
    // Returns the horizontal advance for this outline.
    float GetFill(
        uint* numTriangles,    // OUT: Number of triangles
        const float** vertices // OUT: 2D Vertices of the triangles
    ) const;

private:

    // Sets the height.
    void SetHeight(float ascent, float descent);

    // Compute ascent and descent based on the contours.
    void ComputeHeight();

    // If a derived class wants to expedite creation of fills,
    // it may do it through calling these functions.
    void CreateFill();

    // Removes the cached contour information.
    void ClearContours();

    // Removes the cached fill information.
    void ClearFill();

    // Fills in the triangulation.
    bool GenerateFill(
        uint& numTriangles,
        const float*& triangleVertices
    );

private:

    float m_OffsetX; // 8, 2
    float m_OffsetY; // 12, 3
    float m_Descent; // 16, 4
    float m_Ascent; // 20, 5

    bool m_FillGenerated; // 24
    uint m_NumTriangles; // 28, 7
    const float* m_TriangleVertices; // 32, 4

    uint m_NumContours; // 40, 10
    uint m_NumContourVertices; // 44, 11
    const uint* m_ContourLengths; // 48, 6
    const float* m_ContourVertices; // 56, 7

private:
    fspOutline(const fspOutline&);
    void operator = (const fspOutline&);
};

COWCOUNTEDHLD_DECL(fspOutline, fspOutlinePtr);
COWBTREE_DECL(uint, fspOutlinePtr, fspBtreeUintOutlinePtr);

#endif