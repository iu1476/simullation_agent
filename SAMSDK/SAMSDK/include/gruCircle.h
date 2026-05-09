/* -*- mode: c++ -*- */
#ifndef gruCircle_h
#define gruCircle_h

//
// Includes
//

// begin local includes

#include <cowList.h>
#include <g3dPoint.h>
#include <g3dColor.h>
#include <omiSingleton.h>


//
// Forward declarations
//

class gdrRenderer;

class gruCircleData
{
public:

    gruCircleData(int nVertices = 16);
    ~gruCircleData();
    void destroy();

    void populate();

    int operator==(const gruCircleData& other) const
    {
        return m_nNumVertices == other.m_nNumVertices;
    }
    int operator!=(const gruCircleData& other) const
    {
        return m_nNumVertices != other.m_nNumVertices;
    }

    bool	m_bIsCopy;	// If false, delete memory in destructor 
    int		m_nNumVertices;

    float* m_pfVertices; // Array of (m_nSlices+m_nStacks-1) pointers to float
};

COWLIST_DECL(gruCircleData, gruCircleDataList);
COWCOW_DECL(gruCircleData);


//
// Class definition
//

// NOTE:  To get a triangle, create a circle with 3 verticies.
//        To get a square,   create a circle with 4 verticies
//                           (but remember the radius is to the corner).
//        To get a pentagon, create a circle with 5 verticies.
// If there are 6 or more verticies, the drawing code may reduce
// the verticies for sufficiently small (radius) circles.  This
// should hardly be visible to the eye.

class gruCircle
{
public:

    gruCircle(const g3dPoint& pos, const float   fRadius, int nVerticies = 16, bool bLengthMM = false);
    gruCircle(const g3dListPoint& pos, const float   fRadius, int nVerticies = 16, bool bLengthMM = false);
    gruCircle(const g3dListPoint& pos, const float* pfRadius, int nVerticies = 16, bool bLengthMM = false);
    gruCircle(const gruCircle& toCopy);

    ~gruCircle();

    class DataList : public omiSingleton<DataList>
    {
        friend class omiSingleton<DataList>;
        DataList() {}
    public:
        gruCircleDataList list;
    };

    gruCircle* Copy() const;

    void  DrawFill(gdrRenderer& r) const { Draw(r, false); }
    void  DrawWire(gdrRenderer& r) const { Draw(r, true); }

    void SetColor(const g3dColor& c) { m_cColor = c; }
    const g3dColor& GetColor() const { return m_cColor; }

protected:

    void  Draw(gdrRenderer& r, bool bWire) const;

    g3dListPoint m_cPositions;
    float  m_fRadius;
    float* m_pfRadius;
    bool   m_bLengthMM;	// Radius will be treated as millimeters

private:

    g3dColor m_cColor;

    mutable gruCircleData m_sCircleData;

    gruCircleDataList& m_cDisplayLists;
};

#endif  // #ifdef gruCircle_h