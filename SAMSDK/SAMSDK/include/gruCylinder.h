/* -*- mode: c++ -*- */
#ifndef gruCylinder_h
#define gruCylinder_h

#pragma warning (disable: 4584)

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <cowCOW.h>
#include <cowList.h>
#include <omiSingleton.h>

//
// Forward declarations
//

class g3dXForm;
class gdrRenderer;

//
// Class definition
//

class gruCylinderData
{
public:
    gruCylinderData(int nFacets = 20);
    virtual ~gruCylinderData();
    void destroy();

    int operator==(const gruCylinderData& other) const;
    int operator!=(const gruCylinderData& other) const;

    bool    m_bIsCopy;   // 0, 0 If false, delete memory in destructor 
    int	    m_nFacets; // 4, 1

    float* m_pVertices; // 8, 1 Array of ((m_nFacets+1)*2) points  (3 floats each)
    float* m_pNormals;  // 16, 2 Array of ((m_nFacets+2)*2) normals (3 floats each)
};

COWLIST_DECL(gruCylinderData, gruCylinderDataList);
COWCOW_DECL(gruCylinderData);


class gruCylinder : private gruCylinderData
{
public:

    gruCylinder(
        float fRadius = 1.0f,
        float fHeight = 1.0f,
        int nFacets = 20
    );
    virtual ~gruCylinder();

    // - The bFlushOnly flag will ONLY push the data to the renderer!!
    //   It assumes the renderer has been prepared to receive the data.
    //   Look at the implementation to see what is required.
    // - Passing TRUE for bDynamics will cause only a single facet to be rendered
    void DrawFill(gdrRenderer&, g3dXForm* pXForm = 0, bool bFlushOnly = false, bool bDynamics = false) const;
    void DrawWire(gdrRenderer&, g3dXForm* pXForm = 0, bool bFlushOnly = false, bool bDynamics = false) const;

    class DataList : public omiSingleton<DataList>
    {
        friend class omiSingleton<DataList>;
        DataList() {}
    public:
        gruCylinderDataList list;
    };

private:

    float                    m_fRadius; // 32, 8
    float                    m_fHeight; // 36, 9
    int                      m_nFacets; // 40, 10

    mutable gruCylinderData m_sCylinderData; // 48

    gruCylinderDataList& m_cDisplayLists; // 72, 9

    void TransformPoints(g3dXForm* pXForm, float* pVerts,
        float* pNorms = 0, int nNumVerts = 0) const;

    //////////////////////
    // Hidden
    gruCylinder(const gruCylinder&);
    gruCylinder& operator=(const gruCylinder&);
    int operator==(const gruCylinder&) const;
    int operator!=(const gruCylinder&) const;
};

#endif  // #ifdef gruCylinder_h