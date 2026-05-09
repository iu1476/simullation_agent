/* -*- mode: c++ -*- */
#ifndef gruCone_h
#define gruCone_h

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


class gruConeData
{
public:
    gruConeData(int nFacets = 20);
    virtual ~gruConeData();
    void destroy();

    int operator==(const gruConeData& other) const;
    int operator!=(const gruConeData& other) const;

    bool    m_bIsCopy; // 0 If false, delete memory in destructor 
    int	    m_nFacets; // 4, 1

    float* m_pVertices; // 8, 1 Array of (m_nFacets+2) points  (3 floats each)
    float* m_pNormals;  // 16, 2 Array of (m_nFacets+2) normals (3 floats each)
};

COWLIST_DECL(gruConeData, gruConeDataList);
COWCOW_DECL(gruConeData);


class gruCone : private gruConeData
{
public:

    enum ConeStyleEnm { CONE = 0, CIRCLE_CROSS, CIRCLE, CROSS };

    gruCone(float fRadius = 1.0f,
        float fHeight = 1.0f,
        int   nFacets = 20,
        ConeStyleEnm cStyle = CONE);
    virtual ~gruCone();

    // - The bFlushOnly flag will ONLY push the data to the renderer!!
    //   It assumes the renderer has been prepared to receive the data.
    //   Look at the implementation to see what is required.
    // - Passing TRUE for bDynamics will cause only a single facet to be rendered
    void DrawFill(gdrRenderer&, g3dXForm* pXForm = 0, bool bFlushOnly = false, bool bDynamics = false) const;
    void DrawWire(gdrRenderer&, g3dXForm* pXForm = 0, bool bFlushOnly = false, bool bDynamics = false) const;
    void SetStyle(ConeStyleEnm cStyle) { m_coneStyle = cStyle; }

private:

    float                m_fRadius; // 32, 8
    float                m_fHeight; // 36, 9
    int                  m_nFacets; // 40, 10
    ConeStyleEnm         m_coneStyle; // 44, 11

    mutable gruConeData m_sConeData; // 48

    gruConeDataList& m_cDisplayLists; // 72

    void TransformPoints(g3dXForm* pXForm, float* pVerts,
        float* pNorms = 0, int nNumVerts = 0) const;

    ///////////////////
    // Hidden
    gruCone(const gruCone&);
    gruCone& operator=(const gruCone&);
    int operator==(const gruCone&) const;
    int operator!=(const gruCone&) const;
};

class gruConeDataStore : public omiSingleton<gruConeDataStore>
{
    friend class omiSingleton<gruConeDataStore>;
    gruConeDataStore() {}
public:
    gruConeDataList m_list; // 0
};



#endif  // #ifdef gruCone_h