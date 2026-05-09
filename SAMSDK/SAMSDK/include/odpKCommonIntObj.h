/* -*- mode: c++ -*- */
#ifndef odpKCommonIntObj_h
#define odpKCommonIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// SECTION: Forward declarations 
//
class odpCCommonCTX;

//
// SECTION: Class definition
//

class odpKCommonIntObj : public omuInterfaceObj
{
public:
    odpKCommonIntObj(const omuShortcut&);
    odpKCommonIntObj(const odpKCommonIntObj& copy);
    ~odpKCommonIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    ////////////////////
    // Methods on object

    //
    // Get methods
    //
    omuPrimitive* GetRenderStyle();
    omuPrimitive* GetVisibleEdges();

    omuPrimitive* GetEdgeWfHdColor();
    omuPrimitive* GetEdgeFlSdColor();
    omuPrimitive* GetEdgeLineStyle();
    omuPrimitive* GetEdgeLineThickness();
    omuPrimitive* GetFillColor();
    omuPrimitive* GetOverrideColor();

    omuPrimitive* GetLabelFont();
    omuPrimitive* GetElemLabelUse();
    omuPrimitive* GetElemLabelColor();
    omuPrimitive* GetFaceLabelUse();
    omuPrimitive* GetFaceLabelColor();
    omuPrimitive* GetNodeLabelUse();
    omuPrimitive* GetNodeLabelColor();
    omuPrimitive* GetNodeSymbolUse();
    omuPrimitive* GetNodeSymbolType();
    omuPrimitive* GetNodeSymbolColor();
    omuPrimitive* GetNodeSymbolSize();

    omuPrimitive* GetShrinkUse();
    omuPrimitive* GetShrinkFactor();

    omuPrimitive* GetScaleCoordUse();
    omuPrimitive* GetScaleCoordFactors();

    omuPrimitive* GetTranslucencyUse();
    omuPrimitive* GetTranslucencyFactor();

    omuPrimitive* GetNormalUse();
    omuPrimitive* GetNormalDisplay();
    omuPrimitive* GetNormalShellAndSurfaceColor();
    omuPrimitive* GetNormalBeamSectionN1Color();
    omuPrimitive* GetNormalBeamSectionN2Color();
    omuPrimitive* GetNormalBeamSectionTangentColor();
    omuPrimitive* GetNormalArrowLength();
    omuPrimitive* GetNormalLineThickness();
    omuPrimitive* GetNormalArrowHeadStyle();

protected:

    virtual const odpCCommonCTX& CommonCTX() const = 0;

private:
};

#endif  // #ifdef odpKCommonIntObj_h