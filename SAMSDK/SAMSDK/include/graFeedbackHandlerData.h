/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: graFeedbackHandlerData.h
// 


#ifndef graFeedbackHandlerData_h
#define graFeedbackHandlerData_h

//
// Includes
//

// Begin local includes
//
#include <g3dTypes.h>
#include <g3dPoint.h>
#include <g3dColor.h>
#include <g3dMarker.h>

#include <graFeedbackHandler.h>

#include <cowList.h>
#include <cowBtree.h>
#include <QString>

//
// Camera pos and attributes
struct SViewpoint
{
    g3dVector	v; // orientation axis
    g3dPoint	p; // position of view point - 0 0 0
    float	angle; // angle for orientation - vrml
    float	fov; // field of view
    QString  desc; // viewpoint Description

    // Adding additional viewpoint components for 3dXML
    g3dVector  upVector;
    g3dVector  sightVector;
    g3dVector  rightVector;
    float       targetDistance;
    float       nearPlaneDist;
    float       farPlaneDist;
};

// Class definition
//

class graFeedbackVertex
{
public:
    graFeedbackVertex() : m_bNormal(false) {}
    graFeedbackVertex(const g3dPoint& krp, const g3dColor& krc, const g3dVector* pn = 0,
        float fU = 0.0f, float fV = 0.0f)
        : m_point(krp), m_color(krc), m_bNormal(false)
    {
        if (pn)
        {
            m_normal = *pn;
            m_bNormal = true;
        }
        m_afTex[0] = fU;
        m_afTex[1] = fV;
    }

    ~graFeedbackVertex() {}

    const g3dPoint& GetPoint()     const { return m_point; }
    const g3dColor& GetColor()     const { return m_color; }
    const g3dVector* GetNormalPtr() const { return m_bNormal ? &m_normal : 0; }
    const float* GetTexture()   const { return &m_afTex[0]; }

    void ExpandZ(float fMul) { m_point.Z() *= fMul; }

    int operator == (const graFeedbackVertex& rhs) { return (m_point == rhs.m_point) ? 1 : 0; }

private:
    g3dPoint    m_point;
    g3dColor    m_color;
    g3dVector   m_normal;
    bool         m_bNormal;  // True if m_normal is valid
    float        m_afTex[2]; // Can be changed to 3 or 4 if needed, but no need
                             // waste memory until then.
};

typedef graFeedbackVertex* graFeedbackVertexPtr;
COWLIST_DECL(graFeedbackVertex, ListFeedbackVertex);

COWBTREE_DECL(graFeedbackVertexPtr, int, BtreeFeedbackVertex);
COWCOW_DECL(graFeedbackVertexPtr);


//
// Forward declarations
//

struct SPolygonIndex
{
    bool m_bDepthTest;
    int  m_aiIndex[3];
    int  m_nNumTex;
    unsigned int m_uTexture; // Texture ID (or zero if unused)
};

struct SLineIndex
{
    int m_iLineIndex[2];
    float m_rLineWidthMM;
    g3dLineStyleEnum m_eLineStyle;
    bool m_bDepthTest;
};

struct SStringIndex
{
    QString m_strText;
    QString m_strFontName;
    bool m_bDepthTest;
    float m_fTextAngle;
    graFeedbackVertex m_vertex;
};

struct SMarkerIndex
{
    g3dMarker m_eMarker;
    float m_rMarkerSizeMM;
    int m_iMinPixels;
    bool m_bDepthTest;
    graFeedbackVertex m_vertex;
};

struct SPointIndex
{
    int m_iPointIndex;
    float m_rPointSizeMM;
    bool m_bDepthTest;
};


typedef SPolygonIndex* PolygonIndexPtr;
COWLIST_DECL(SPolygonIndex, ListPolygonIndex);
COWCOW_DECL(SPolygonIndex);

typedef SLineIndex* LineIndexPtr;
COWLIST_DECL(LineIndexPtr, ListLineIndex);
COWCOW_DECL(LineIndexPtr);

typedef SStringIndex* StringIndexPtr;
COWLIST_DECL(StringIndexPtr, ListStringIndex);
COWCOW_DECL(StringIndexPtr);

typedef SMarkerIndex* MarkerIndexPtr;
COWLIST_DECL(MarkerIndexPtr, ListMarkerIndex);
COWCOW_DECL(MarkerIndexPtr);

typedef SPointIndex* PointIndexPtr;
COWLIST_DECL(PointIndexPtr, ListPointIndex);
COWCOW_DECL(PointIndexPtr);

struct graDepthEntry;

// Creating bodies based on similiar data 
// Starting with Color per body concept
class graFeedbackBody
{
public:
    graFeedbackBody() {}
    graFeedbackBody(int c, bool bIsAnnotation) : m_color(c), m_bIsAnnotation(bIsAnnotation) {}
    ~graFeedbackBody();

    int operator == (const graFeedbackBody& rhs)
    {
        if ((m_color == rhs.m_color) && (m_bIsAnnotation == rhs.m_bIsAnnotation))
            return 1;

        return 0;
    }

    int GetColor() const { return m_color; }
    g3dColor GetWriteColor() const;
    const ListPolygonIndex& GetPolygonList() const { return m_polygonIndexList; }
    const ListLineIndex& GetLineList() const { return m_lineIndexList; }
    const SLineIndex* GetLineIndex(int i) { return m_lineIndexList.Get(i); }
    int GetLineListSize() const { return m_lineIndexList.Length(); }

    bool IsAnnotation() const { return m_bIsAnnotation; }

    void AddPolygonIndex(SPolygonIndex& rPolygonIndex) { m_polygonIndexList.Append(rPolygonIndex); }
    void AddLineIndex(SLineIndex* pLineIndex) { m_lineIndexList.Append(pLineIndex); }

private:
    //int m_BodyId;  TO BE DECIDED - do we need id?
    int	m_color;
    bool 	m_bIsAnnotation;

    ListPolygonIndex	m_polygonIndexList;
    ListLineIndex	m_lineIndexList;
};


typedef graFeedbackBody* BodyPtr;
COWLIST_DECL(BodyPtr, ListBodies);
COWCOW_DECL(BodyPtr);

class graFeedbackHandlerData : public graFeedbackHandler
{
public:
    graFeedbackHandlerData(bool bTransformedData = false,
        bool bUseColorBodies = false,
        bool bUseVertexNormals = true,
        bool bUseBTree = true);
    ~graFeedbackHandlerData();

    bool DepthSort(graFeedbackHandler* target, bool bFast = false, bool bReverse = false);

    //////////////////////////////////
    // feedback handler methods

    // Attrs - sizes are in MM
    void MarkerSize(float fMarkerSizeMM, int nMinPixels);
    void PointSize(float fPointSizeMM);
    void LineSize(float fLineSizeMM);
    void LineStyle(g3dLineStyleEnum eLineStyle);
    void TextFont(const QString& textFont);
    void DepthTest(bool  bDepthTest);
    void PrecisionText(bool  bPrecisionText);
    bool TextAngle(float fTextAngle = 0.f);

    // Raw primitives - positions are in pixels as returned by Open GL feedback
    void PointImpl(const g3dPoint&, const g3dColor&);
    void LineImpl(const g3dPoint[2], const g3dColor[2]);
    void PolygonImpl(const g3dPoint*, const g3dColor*, int,
        const g3dVector* kn = 0,
        unsigned int uTexture = 0, int nTexCoords = 0,
        const float* pTex = 0);
    void StringImpl(const QString&, const g3dPoint&, const g3dColor&);
    void MarkerImpl(const g3dMarker&, const g3dPoint&, const g3dColor&);
    void ViewpointImpl(const g3dVector&, const g3dPoint&, float, float, const QString&);

    void setAnnotationsFlag(bool bFlg) { m_bAnnotations = bFlg; }
    bool IsAnnotation() { return m_bAnnotations; }

    void FacetNormalsNeeded(bool bFlg) { m_bUseFacetNormals = bFlg; }
    bool GetFacetNormalsNeededFlag() { return m_bUseFacetNormals; }

    float    GetXGeomLength() const { return m_rXmax - m_rXmin; }
    float    GetYGeomLength() const { return m_rYmax - m_rYmin; }
    float    GetZGeomLength() const { return m_rZmax - m_rZmin; }
    float    GetGeomModelScale() const;

    g3dPoint GetCenterOfRotation() const { return g3dPoint((m_rXmax + m_rXmin) / 2., (m_rYmax + m_rYmin) / 2., (m_rZmax + m_rZmin) / 2.); }
    float    GetModelSphereRadius() const;


    bool CopyAnnotations(graFeedbackHandler& target);

    // Accessors
    const ListFeedbackVertex& GetVertexList() const { return m_vertexList; }
    const ListPolygonIndex& GetPolygonList() const { return m_polygonIndexList; }
    const ListLineIndex& GetLineList() const { return m_lineIndexList; }
    const ListStringIndex& GetStringList() const { return m_stringIndexList; }
    const ListMarkerIndex& GetMarkerList() const { return m_markerIndexList; }
    const ListPointIndex& GetPointList() const { return m_pointIndexList; }

    const ListPolygonIndex& GetAnnPolyList() const { return m_AnnPolyIndxList; }
    const ListLineIndex& GetAnnLineList() const { return m_AnnLineIndxList; }
    const ListStringIndex& GetAnnStrList() const { return m_AnnStrIndxList; }

    // Get the body pointer from the body list
    graFeedbackBody* GetBody(const g3dColor& c, bool bIsAnnotation);

protected:

    BtreeFeedbackVertex m_vertexBtree;
    ListFeedbackVertex	m_vertexList;

    ListPolygonIndex	m_polygonIndexList;
    ListLineIndex	m_lineIndexList;
    ListStringIndex	m_stringIndexList;
    ListMarkerIndex	m_markerIndexList;
    ListPointIndex	m_pointIndexList;

    ListPolygonIndex	m_AnnPolyIndxList; // Legend and other static boxes
    ListLineIndex	m_AnnLineIndxList;
    ListStringIndex	m_AnnStrIndxList;

    SViewpoint		m_sViewpoint; // This needs to converted to a List later
                      // We should plan to support multiple viewports

    bool		m_bAnnotations;

    // Temporary variables- only to be used with the class
    // to keep track of attributes when walking through the feedback
    // data. This is the state information
    QString		m_strCurFontName;
    g3dLineStyleEnum	m_eCurLineStyle;
    float		m_fCurLineWidthMM;
    float		m_fCurPointSizeMM;
    float		m_fCurMarkerSizeMM;
    int			m_iCurMinPixels;
    bool		m_bDepthTest;

    float		m_rXmin;
    float		m_rXmax;
    float		m_rYmin;
    float		m_rYmax;
    float		m_rZmin;
    float		m_rZmax;

    // Bodies concept
    ListBodies 		m_BodyList;
    graFeedbackBody* m_pCurrentBody;
    bool		m_bUseColorBodies;

    bool		m_bUseFacetNormals;
    float		m_fTextAngle;
private:

    void AddPolygonIndex(SPolygonIndex& rPolygonIndx, const g3dColor& color);
    void AddLineIndex(SLineIndex* pLineIndx, const g3dColor& color);

    // the return value is the position index
    int  AddVertex(const g3dPoint&, const g3dColor&, const g3dVector* pkn = 0,
        int nTexCoords = 0, const float* pTex = 0);

    void ComputePolyBounds(graDepthEntry* pEntry, int nLength, int* pIndex);
    bool AddPrimitive(graDepthEntry* pEntry, graDepthEntry* pLocation);
    bool SplitWithTri(graDepthEntry* pEntry, graDepthEntry* pCmpEntry);

    bool m_bTransformedData;  // If true, can call DepthSort().
                  // If false, can call GetGeomModelScale(), GetCenterOfRotation(),
                  //     and Get[XYZ]GeomLength().
    bool m_bUseBTree;

    // These variables are used by DepthSort and methods it calls
    int m_nNumPrims;
    int m_nMaxPrims;
    graDepthEntry* m_pEntries;

    //////////////////
    // Hidden
    graFeedbackHandlerData(const graFeedbackHandlerData&);
    graFeedbackHandlerData& operator=(const graFeedbackHandlerData&);
    int operator==(const graFeedbackHandlerData&) const;
    int operator!=(const graFeedbackHandlerData&) const;
};

#endif 