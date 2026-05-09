/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaFrameIntObj.h
// 
// Description:
//

#ifndef odaFrameIntObj_h
#define odaFrameIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <odbFrame.h>

#include <QString>
#include <odaShortcut.h>


//
// SECTION: Forward declarations 
//


//
// SECTION: Class definition
//

class odaFrameIntObj : public omuInterfaceObj
{
public:
    odaFrameIntObj( const odaShortcut &, const odbFrame& );
    odaFrameIntObj( const odaFrameIntObj  &copy );
    ~odaFrameIntObj();

    // used for dynamic typing.
    static const char *TypeName();


    // Methoda on object
    omuPrimitive*  ConstructField(omuArguments& args); 


    // Member access methods
    omuPrimitive*  GetIncrementNumber();
    omuPrimitive*  GetXValue();
    omuPrimitive*  GetMode();
    omuPrimitive*  GetFrequency();
    omuPrimitive*  GetDescription();
    omuPrimitive*  GetFieldCon();
    omuPrimitive*  GetDomain();
    omuPrimitive*  GetModeNum();
    omuPrimitive*  GetIsImaginary();
    omuPrimitive*  GetAssocFrame();
    omuPrimitive*  GetLoadCase();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

    const odbFrame& odbFrameObject() const { return _frame; }

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
	const QString &,
	const QString &,
	omuArguments &) const;
    
    const omuShortcut &BaseShortcut() const { return shortcut;}

private:
    odbFrame _frame; 
    odaShortcut shortcut;
};

#endif  // #ifdef odaFrameIntObj_h
