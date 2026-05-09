#ifndef sesKAutoColorsIntObj_h
#define sesKAutoColorsIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// SECTION: Class definition
//

class sesKAutoColorsIntObj : public omuInterfaceObj
{
public:
    sesKAutoColorsIntObj(const omuShortcut&, bool isXy = false);
    ~sesKAutoColorsIntObj();

    static const char* TypeName();    // used for dynamic typing.
    omuPrimitive* SetValues(omuArguments& args);
    omuPrimitive* GetAutoColors();

    virtual omuPrimitive* Copy() const;
private:
    bool m_isXy;

    sesKAutoColorsIntObj(const sesKAutoColorsIntObj&);
};

#endif  // #ifdef sesKAutoColorsIntObj_h
