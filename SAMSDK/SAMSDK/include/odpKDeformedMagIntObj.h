/* -*- mode: c++ -*- */
#ifndef odpKDeformedMagIntObj_h
#define odpKDeformedMagIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odpCCommonCTX.h>

//
// SECTION: Forward declarations 
//

//
// SECTION: Class definition
//

class odpKDeformedMagIntObj : public omuInterfaceObj
{
public:
    odpKDeformedMagIntObj( const odpCDeformedMagCTX  &context );
    odpKDeformedMagIntObj( const odpKDeformedMagIntObj& copy );
    ~odpKDeformedMagIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    //
    // Get methods
    //
    odpCDeformedMagCTX& GetContext() { return  context; }

    //
    // Set methods
    //
    omuPrimitive* SetAttributes( omuArguments  &args );
    omuPrimitive* SetDeformedMagMode( omuArguments  &args );
    omuPrimitive* SetDeformedMagUniform( omuArguments  &args );
    omuPrimitive* SetDeformedMagNonuniform( omuArguments  &args );

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

private:
    odpCDeformedMagCTX context;
};

#endif  // #ifdef odpKDeformedMagIntObj_h
