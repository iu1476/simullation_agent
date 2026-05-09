/* -*- mode: c++ -*- */
#ifndef odpKDisplayIntObj_h
#define odpKDisplayIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// SECTION: Forward declarations 
//
class odpCDisplayCTX;

//
// SECTION: Class definition
//

class odpKDisplayIntObj : public omuInterfaceObj
{
public:
    odpKDisplayIntObj(const omuShortcut&);
    odpKDisplayIntObj(const odpKDisplayIntObj& copy);
    virtual ~odpKDisplayIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    //
    // Get methods
    //
    omuPrimitive* GetPlotState();
    omuPrimitive* GetPlotStateInternal();

    // Set methods
    //

protected:

    static bool ProcessArgs(omuArguments& args, odpCDisplayCTX&);

    virtual const odpCDisplayCTX& DisplayCTX() const = 0;
};

#endif  // #ifdef odpKDisplayIntObj_h