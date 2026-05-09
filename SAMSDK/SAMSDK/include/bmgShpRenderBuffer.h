/* -*- mode: c++ -*- */
#ifndef bmgShpRenderBuffer_h
#define bmgShpRenderBuffer_h

//
// SECTION: System includes
//

//
// Begin local includes
//

#include <QString>
#include <cowList.h>

#include <gnwTypes.h>
#include <g3dTypes.h>

#include <g3dPoint.h>
#include <g3dVector.h>
#include <g3dMarker.h>
#include <g3dColor.h>
#include <g3dXForm.h>

#include <odiCTypes.h>
#include <odiCEnums.h>

#include <odpCEnums.h>

//
// SECTION: Forward declarations
//
class gdrRenderer;
class gnwNode;

//
//
//

class bmgShpRenderBuffer
{
public:
    bmgShpRenderBuffer(gdrRenderer& renderer, gnwNode* node);
    bmgShpRenderBuffer(const bmgShpRenderBuffer& copy);

    ~bmgShpRenderBuffer();

    const g3dXForm& InitialXForm() const { return initialXForm; }

    void  Begin(const g3dPrimitiveEnum  prim);
    void  Begin(const gnwGRPrimitiveEnum  prim);
    void  End(const odpCShpRenderEndTypeEnm prim);
    void  End();
    void  AddVertex(const g3dPoint& vertex);
    void  AddNormal(const g3dVector& normal);
    void  AddColor(const g3dColor& color);
    void  AddScalar(const float  scalar);
    void  AddString(const QString& string,
        const g3dPoint& point);
    void  AddMarker(const g3dMarker& marker,
        const g3dPoint& point,
        const float size);
    void  AddXForm(const g3dXForm& xForm);
    void  AddLighting(const bool lighting);
    void  AddLineThickness(const g3dLineThicknessEnum lineThickness);
    void  AddLineStyle(const g3dLineStyleEnum lineStyle);
    void  AddDepthTest(const odpCShpDepthTestEnm depthTest);

    void  SetObjectId(int);
    float GetMarkerScaling() { return markerScaling; }
    void SetMarkerScaling(float val) { markerScaling = val; }
    gdrRenderer& Renderer() { return renderer; }

private:

    gdrRenderer& renderer; // 0, 0
    gnwNode* node; // 8, 1

    bool g3dActive, gnwActive, resetXForm; // 16, 16; 17, 17; 18, 18
    g3dXForm initialXForm; // 20, 5
    float markerScaling; // 84, 21
};

#endif // #ifndef bmgShpRenderBuffer_h