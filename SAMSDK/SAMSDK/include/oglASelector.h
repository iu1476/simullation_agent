#ifndef oglASelector_h
#define oglASelector_h

//
// Includes
//

// begin local includes

#include <BasicConstants.h>

#include <g3dTypes.h>
#include <g3dPoint.h>
#include <g3dXForm.h>
#include <g3dCamera.h>
#include <g3dRay.h>
#include <gdrASelector.h>
#include <oglTarget.h>
#include <oglGlyphServer.h>
#include <oglPipeline.h>


//
// Forward declarations
//

class oglGlyphServer;
class oglPipeline;
class oglClipper;
class g3dStudio;


//
// Class definition
//

class oglASelector : public gdrASelector
{
public:

    oglASelector(oglGlyphServer&, oglPipeline&, oglClipper&);
    virtual ~oglASelector();

    void MakeCurrent(const oglTarget&);
    void SetBoxAp(const g3dPoint& min,
        const g3dPoint& max,
        g3dApertureTypeEnum a);
    void SetAreaAp(const g3dListPoint& list);

    // Directives
    // WARNING: Must be called BEFORE final ModelXForm() and AFTER Camera()
    void SetBoxApBuffer(const float xMM, const float yMM);

    // Camera and ModelXForm
    void Camera(const g3dCamera&);
    void ModelXForm(const g3dXForm&, float fScale = 1.f, int nFlag = 1);

    // Geometric Primitives - procedural
    void Begin(g3dPrimitiveEnum ePrim) { nv = 0;  prim = ePrim; }
    void Vertex(const g3dPoint&);
    void End(bool bQuiet = false);

    void Color(const g3dColor& color);
    void Normal(const g3dVector& norm);

    // Geometric Primitives - bulk
    void Primitive(g3dPrimitiveEnum,
        int nVertexCount,
        const g3dPoint* pVertexes,
        const g3dVector* pNormalVectors = 0,
        const g3dColor* pColors = 0
    );

    // Glyph Primitives
    void String(const QString&,
        const g3dPoint&,
        gdrPositionEnum);
    void Marker(const g3dMarker&,
        const g3dPoint&,
        gdrPositionEnum);

    // Attributes
    void MarkerSize(float sizeMM, int minPixels) { glyphSrv.MarkerSize(sizeMM, minPixels); }
    void TextFont(const QString& f) { glyphSrv.TextFont(f); }

    void PointSize(float fPointSizeMM) {}
    void LineSize(float fLineSizeMM) {}
    void LineStyle(g3dLineStyleEnum eLineStyle) {}
    void DepthTest(bool bDepthTest) {}
    void Studio(const g3dStudio&) {}

    // Modes
    void PrecisionText(bool) {}

    // HitDetection
    bool HitDetected(float*, g3dPoint*);

    // Clip plane specified by model unit vector and value.  Up to 6 planes can be
    // active so the 0 <= nPlane <= 5. WARNING: Must be enabled separately!
    bool ClipPlane(int nPlane, const g3dVector& v, float fVal)
    {
        return pipeline.ClipPlane(nPlane, v, fVal);
    }
    // Enable the specified clip plane. Pass -1 (default) to enable all declared clip planes.
    bool EnableClipPlane(int nPlane = -1) { return pipeline.EnableClipPlane(nPlane); }
    // Disable the specified clip plane. Pass -1 (default) to disable all declared clip planes.
    bool DisableClipPlane(int nPlane = -1) { return pipeline.DisableClipPlane(nPlane); }
    // Disable and remove the specified clip plane. Pass -1 (default) to affect all clip planes.
    bool EndClipPlane(int nPlane = -1) { return pipeline.EndClipPlane(nPlane); }

    // Queries

    virtual bool InRange(float fX, float fY, float fZ, float fRadius, int nClipPlanes);
    virtual bool InViewport(float fX, float fY, float fZ, float fRadius, int nClipPlanes)
    {
        return pipeline.InViewport(fX, fY, fZ, fRadius, nClipPlanes);
    }


    const g3dCamera& GetCamera() const;
    g3dXForm  GetModelXForm(int nFlag = 1) const;
    float      GetLayerScale() const { return fLayerScale; }
    g3dRay    GetWCRay(const g3dPoint& p) const;
    g3dPoint  GetViewportPos(const g3dPoint& p) const;
    g3dPoint  GetWorldPos(const g3dPoint& p) const;

    float GetWidth(const QString& s) const;
    float GetWidth(const g3dMarker& m) const;
    float GetHeight(const QString& s, float* descent = 0) const;
    float GetHeight(const g3dMarker& m) const;
    float GetVPWidth() const { return m_oglTarget.GetViewportWidthMM(); }
    float GetVPHeight() const { return m_oglTarget.GetViewportHeightMM(); }
    float GetPixelResolutionX() const;
    float GetPixelResolutionY() const;

protected:

    // Get index for indirection. 
    // All derivatives must use this indirection when buffering the
    // data of a primitive, this prevents unecessary copies when
    // swapping of indexes (for g3dTriStrip, etc.) occurs
    int Idx(int i) const { return m_nIdx[i]; }

    void ProcessVertex(int vidx, const g3dPoint& vert)
    {
        m_vtx[Idx(vidx)] = vert;
        m_bCP[Idx(vidx)] = pipeline.InsideClipPlane(vert, 0, -1);
    }
    void ProcessPoint();
    void ProcessLine();
    void ProcessTri();
    void ProcessQuad(bool tf);

private:

    void Swap(int a, int b) { m_nIdx[a] ^= m_nIdx[b]; m_nIdx[b] ^= m_nIdx[a]; m_nIdx[a] ^= m_nIdx[b]; }


    //    void ScoreV(int nv);

        // returns true if the sample point is modified by the function
    bool ScoreVBuf(int nv);

    void InitSample();

    // Hit Reports
    void Reset() { m_bInside = false; m_bOutside = false; }
    void Inside() { m_bInside = true; }
    void Crossing() { m_bInside = true;  m_bOutside = true; }
    void Outside() { m_bOutside = true; }

    // IntersectBoxes:  a bounding box test for picking text and markers
    void IntersectBoxes(
        const g3dPoint& apMin,
        const g3dPoint& apMax,
        const g3dPoint& extentMin,
        const g3dPoint& extentMax
    );


    // State machine
    int               nv;  // 6640, 1660
    g3dPrimitiveEnum prim; // 6644, 1661


    oglGlyphServer& glyphSrv; // 6648, 831
    oglPipeline& pipeline; // 6656, 832
    oglClipper& clipper; // 6664, 833

    oglTarget m_oglTarget; // 6672

    // The next two are the box aperature
    g3dPoint             pmin; // 7156, 1789; 7160, 1790; 7164, 1791; 7168, 1792
    g3dPoint             pmax; // 7172, 1793; 7176, 1794; 7180, 1795; 7184, 1796
    g3dListPoint   	  aArea; // 7192, 1798
    g3dListPoint   	  aAreaSav; 	// 7224, 1806 Need backup for reentrancy

    g3dPoint             pminStart; // 7256, 1814; 7260, 1815; 7264, 1816; 7268, 1817
    g3dPoint             pmaxStart; // 7272, 1818; 7276, 1819; 7280, 1820; 7284, 1821

    g3dXForm             pem; // 7288 pick expansion matrix
    g3dXForm             mtc; // 7352 model to clip
    g3dXForm             mtcInv; // 7416
    bool                 mtcInverted; // 7480
    float		  fLayerScale; // 7484, 1871


    int       m_nIdx[4]; // 7488, 1872; 7492, 1873; 7496, 1874; 7500, 1875 
    g3dPoint m_vtx[4];     // 7504, 1876 Buffers for assembly
    g3dPoint m_vbuf[64];   //  7568, 1892 Buffers for clipping
    bool      m_bCP[4];     // 8592, Buffers for clip plane

    bool m_bInside; // 8596,
    bool m_bOutside; // 8597
    // used in hit detection

    // data on sample hit point
    g3dPoint sample; // 8600, 2150;8604, 2151;8608, 2152;8612, 2153;
    float zValue; // 8616, 2154

    // Hidden
    oglASelector(const oglASelector&);
    oglASelector& operator=(const oglASelector&);
    int operator==(const oglASelector&) const;
    int operator!=(const oglASelector&) const;
};


#endif  // #ifdef oglASelector_h

