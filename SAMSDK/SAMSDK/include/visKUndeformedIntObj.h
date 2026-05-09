/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKUndeformedIntObj.h
// 
// Description:
//
//      +------+  +------------+  +--------+  **************  +------------+
//      |      |  | Undeformed |  |        |  * Undeformed *  |            |
//      | Mode |--|            |--| Python |--* Interface  *--| ?????????? |
//      |      |  | CMD        |  |        |  * Object     *  |            |
//      +------+  +------------+  +--------+  **************  +------------+
//     
//

#ifndef visKUndeformedIntObj_h
#define visKUndeformedIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// SECTION: Forward declarations 
//
class  visCPlotModeCTX;
class  odpCCommonCTX;
class  visKScene;

//
// SECTION: Class definition
//

class visKUndeformedIntObj : public omuInterfaceObj
{
public:
    visKUndeformedIntObj( const omuShortcut&, visKScene *scene );
    visKUndeformedIntObj( const visKUndeformedIntObj& copy );
    ~visKUndeformedIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    ////////////////////
    // Methods on object

    // This really takes the set of undeformedShape options
    omuPrimitive*  SetAttributes( omuArguments &args );

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

private:
    visKScene *scene;

    // helper functions
    const visCPlotModeCTX &PlotModeContext() const;
    void UpdateContext( const odpCCommonCTX &context );
};

#endif  // #ifdef visKUndeformedIntObj_h
