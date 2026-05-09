#ifndef visKDefaultOdbDisplayIntObj_h
#define visKDefaultOdbDisplayIntObj_h

// Begin local includes
#include <sesKDisplayIntObj.h>

class visKDefaultOdbDisplayIntObj : public sesKDisplayIntObj
{
public:
    visKDefaultOdbDisplayIntObj(const omuShortcut&, smgScene*);
    visKDefaultOdbDisplayIntObj(const visKDefaultOdbDisplayIntObj& copy);
    ~visKDefaultOdbDisplayIntObj();

    static const char* TypeName();

    // Member access methods
    omuPrimitive* CommonOptions();
    omuPrimitive* SuperimpOptions();
    omuPrimitive* ContourOptions();
    omuPrimitive* DeformedShapeOptions();
    omuPrimitive* OrientationOptions();
    omuPrimitive* SymbolOptions();
    omuPrimitive* UndeformedShapeOptions();
    omuPrimitive* BasicOptions();
    omuPrimitive* SFMovieOptions();
    omuPrimitive* THMovieOptions();
    omuPrimitive* DisplayBodyShapeOptions();
    omuPrimitive* CutOptions();
    omuPrimitive* FreeBodyOptions();

    omuPrimitive* GetDeformedMagAutoValue();

    // needed to support cow_List of omu_primitive cows
    virtual omuPrimitive* Copy() const;
};

#endif