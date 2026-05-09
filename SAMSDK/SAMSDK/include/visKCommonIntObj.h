/* -*- mode: c++ -*- */
#ifndef visKCommonIntObj_h
#define visKCommonIntObj_h

//
// Begin Local Includes
//
#include <odpKCommonIntObj.h>

//
// SECTION: Forward declarations 
//
class  visCPlotModeCTX;
class  odpCCommonCTX;
class  visKScene;

//
// SECTION: Class definition
//

class visKCommonIntObj : public odpKCommonIntObj
{
public:
    visKCommonIntObj(const omuShortcut&, visKScene* scene);
    visKCommonIntObj(const visKCommonIntObj& copy);
    ~visKCommonIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    ////////////////////
    // Methods on object

    // This really takes the set of Contour 
    omuPrimitive* SetAttributes(omuArguments& args);

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    omuPrimitive* GetDeformedMagMode();
    omuPrimitive* GetDeformedMagAutoValue();
    omuPrimitive* GetDeformedMagUniform();
    omuPrimitive* GetDeformedMagNonuniform();

    void SetIsLinking() { isLinking = true; }

private:
    visKScene* scene; //73
    bool isLinking; //592

    const visCPlotModeCTX& PlotModeContext() const;
    const odpCCommonCTX& CommonCTX() const;

    void UpdateContext(const odpCCommonCTX&);
};

#endif  // #ifdef visKCommonIntObj_h
