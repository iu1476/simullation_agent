/* -*- mode: c++ -*- */
#ifndef bmgElemColorTable_h
#define bmgElemColorTable_h

// Begin local includes
#include <omuVarrayInt.h>
#include <g3dColorArray.h>
// End Local Includes
#include <assert.h>

// Forward Declarations
class bmeMesh;
class bmeFEMElemList;
class bmeFEMFaceList;
class bmeFEMEdgeList;

//
// Class Declaration
//

class bmgElemColorTable
{
public:
    bmgElemColorTable(const bmeMesh* mesh);
    ~bmgElemColorTable();

    void AddElements(const bmeFEMElemList& elemList, const g3dColor& color);
    void AddElements(const omuVarrayInt& elemList, const g3dColor& color);
    void AddElementFaces(const bmeFEMFaceList& faceList, const g3dColor& color);

    int NumColors() const { return _numColors; }

    g3dColor Color(int index) const 
    {
        assert(index >= 0 && index < _numColors);
        return _colors->GetColor((unsigned int)index);
    }

    void DeleteColor(int index);
    bool DeleteColor(const g3dColor& color);
    void ClearColors();

    // Returns true if some elements are only partially colored.
    bool ElementsPartiallyColored() const { return _partialElemColor; }

    // Get the color array and array of attributes, used for drawing strips.
    // This assumes ElementsPartiallyColored() is false!
    const g3dColorArray& ColorArray() const { return *_colors; }
    const g3dElemAttr* const* ElemClassColorAttributes();

    // Make the given edge list unique, in such a way that the edges
    // in the list are those with the dominant color.
    // If no visible elems list is provided, assumes all elems are visible.
    void SetUniqueEdges(bmeFEMEdgeList* edges, const bmeFEMElemList* visibleElems = 0) const;

    // These methods get all faces/edges (non-unique) having a given color.
    // Pass colorId of -1 to get faces/edges with no color defined.
    // Optionally pass list of visible (display group) elements.
    // Return value is number of faces/edges with that color.
    int GetFaces(int colorId,
        const bmeFEMElemList* visibleElems,
        bmeFEMFaceList& returnedFaces) const;

    int GetEdges(int colorId,
        const bmeFEMElemList* visibleElems,
        bmeFEMEdgeList& returnedEdges) const;

    // get all elements associated with a given color
    const bmeFEMElemList* GetElements(int colorId) const;

    // These methods assume all elems are visible (no display groups) and 
    // are slow compared to the above methods.  Return -1 if no color defined.
    int GetElemColor(uint elemId) const;
    int GetFaceColor(uint elemId, uint faceId) const;
    int GetEdgeColor(uint elemId, uint faceId, uint edgeId) const;

private:
    bmgElemColorTable(const bmgElemColorTable&);
    bmgElemColorTable& operator= (const bmgElemColorTable&);

    int AddColor(const g3dColor& color);

    void CheckPartialColorByDim();
    void ClearAttribCache();

    int _numColors; // 0, 0
    g3dColorArray* _colors; // 8, 1
    bmeFEMElemList** _elemLists; // 16, 2
    bmeFEMFaceList** _faceLists; // 24, 3
    bmeFEMEdgeList** _edgeLists; // 32, 4

    bmeFEMElemList* _solidElems; // 40, 5;
    bmeFEMElemList* _shellElems; // 48, 6;
    bmeFEMElemList *_beamElems;  // 56, 7

    g3dElemAttr** _elemColorIds; // 64, 8
    omuVarrayInt _numElemsPerClass; // 72

    const bmeMesh* _mesh; // 104, 13

    // Flag if some elements are only partially colored.
    bool _partialElemColor; // 112

};
#endif  // ifndef bmgElemColorTable_h