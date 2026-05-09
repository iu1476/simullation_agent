/* -*- mode: c++ -*- */
#ifndef gruSphere_h
#define gruSphere_h

#pragma warning (disable: 4584)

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

class gdrRenderer;
class gdrXForm;

//
// Class definitions
//

class gruSphereData
{
public:

    // FYI:  -2 is a flag to indicate the constant values in the .C files
    //       should be used.
    gruSphereData(int nSlices = -2, int nStacks = -2);
    virtual ~gruSphereData();
    void destroy();

    int operator==(const gruSphereData& other) const;
    int operator!=(const gruSphereData& other) const;

    bool	m_bIsCopy;	// 0 If false, delete memory in destructor 
    int		m_nSlices;	// 4, 1 -1 indicates use m_fPctSlices
    int		m_nStacks;	// 8, 2 -1 indicates use m_fPctStacks

    float** m_ppfWireVertices; // 16, 2 Array of (m_nSlices+m_nStacks-1) pointers to float
    float** m_ppfShadedVertices; // 24, 3
    float** m_ppfNormals; // 32, 4
};

COWLIST_DECL(gruSphereData, gruSphereDataList);
COWCOW_DECL(gruSphereData);


class gruSphere : private gruSphereData
{
public:

    gruSphere();
    gruSphere(const g3dPoint& pos, const float radius, int   nSlices = 6, int nStacks = 4);
    gruSphere(const g3dPoint& pos, const float radius, float fPctSlices, float fPctStacks);
    gruSphere(const g3dListPoint& pos, const float radius, int   nSlices = 6, int nStacks = 4);
    gruSphere(const g3dListPoint& pos, const float radius, float fPctSlices, float fPctStacks);
    virtual ~gruSphere();

    class DataList : public omiSingleton<DataList>
    {
        friend class omiSingleton<DataList>;
        DataList() {}
    public:
        gruSphereDataList list;
    };

    virtual gruSphere* Copy() const;

    /////////////////////////
    // Arrow geometry
    void SetPosition(const g3dPoint& p) { m_cPositions.Get(0) = p; m_cPositions.Get(0).HNormalize(); }
    void SetRadius(const float r) { m_fRadius = r; }
    void Set(const g3dPoint& p, const float r) {
        m_cPositions.Get(0) = p; m_fRadius = r;
        m_cPositions.Get(0).HNormalize();
    }
    void AddPosition(const g3dPoint& p) { g3dPoint ph(p); ph.HNormalize(); m_cPositions.Append(ph); }


    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer&, bool bViewDynamics = false,
        bool bTestVisible = true) const;
    virtual void DrawStdWire(gdrRenderer&, bool bViewDynamics = false,
        bool bTestVisible = true) const;
    virtual void DrawFill(gdrRenderer&) const;
    virtual void DrawStdFill(gdrRenderer&) const;

    // Customization methods
    void SetSlices(int n);
    void SetStacks(int n);
    void SetSlicesPercent(float r);
    void SetStacksPercent(float r);

    void ResetSlices() {
        m_nSlices = 6;
        m_sSphereData.m_ppfWireVertices = 0;
        m_sSphereData.m_ppfShadedVertices = 0;
    }
    void ResetStacks() {
        m_nStacks = 4;
        m_sSphereData.m_ppfWireVertices = 0;
        m_sSphereData.m_ppfShadedVertices = 0;
    }
    void SetColor(const g3dColor& c) { m_cColor = c; }
    void SetLengthMM(bool bTreatLengthAsMM) { m_bLengthMM = bTreatLengthAsMM; }


    /////////////////////////////////
    // Retrieval Methods
    const g3dPoint& GetPosition() const { return m_cPositions.ConstGet(0); }
    float GetRadius()   const { return m_fRadius; }

    int GetSlices()   const;
    int GetStacks()   const;

    const g3dColor& GetColor()    const { return m_cColor; }

protected:

    void DrawWireCommon(
        gdrRenderer&, const g3dListPoint&,
        int nSlices, int nStacks,
        bool bViewDynamics = false,
        bool bTestVisible = true
    ) const;

    void DrawWireCommon(
        gdrRenderer&, const g3dListPoint&,
        float fSlicesPct, float fStacksPct,
        bool bViewDynamics = false,
        bool bTestVisible = true
    ) const;

    void DrawFillCommon(
        gdrRenderer&, const g3dListPoint&,
        int nSlices, int nStacks
    ) const;

    void DrawFillCommon(
        gdrRenderer&, const g3dListPoint&,
        float fSlicesPct, float fStacksPct
    ) const;

    g3dListPoint m_cPositions; // 56

private:

    // Determine number of vertices between lines
    bool ComputeSpacing(int& nSlices,
        int& nStacks,
        int* pnSliceFill = 0,
        int* pnStackFill = 0) const;

    g3dColor  m_cColor; // 88, 22
    float	  m_fRadius; // 104, 26
    float	  m_fPctSlices; // 108, 27
    float	  m_fPctStacks; // 112, 28
    bool      m_bLengthMM;	// 116 Length will be treated as millimeters


    mutable gruSphereData m_sSphereData; // 120 Only valid if m_nLists != 0;

    gruSphereDataList& m_cDisplayLists; // 160, 20
};

#endif  // #ifdef gruSphere_h