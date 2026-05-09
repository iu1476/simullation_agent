/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////
//
// File Name: odaLoadCaseIntObj.h
//
// Description:
//

#ifndef odaLoadCaseIntObj_h
#define odaLoadCaseIntObj_h

// System includes

// Begin Local Includes
#include <omuInterfaceObj.h>
#include <odbLoadCase.h>
#include <odaShortcut.h>
// End Local Includes


class odaLoadCaseIntObj : public omuInterfaceObj
{
public:
    odaLoadCaseIntObj( const odaShortcut &sc, const odbLoadCase& );
    odaLoadCaseIntObj( const odaLoadCaseIntObj  &copy );
    ~odaLoadCaseIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    // Methods on object

    // Member access methods
    omuPrimitive*  GetName();

    // 
    virtual omuPrimitive  *Copy () const;

    inline odbLoadCase loadCase() const {return 
            odbLoadCase(m_loadCase.name());}

    const omuShortcut &BaseShortcut() const { return shortcut;}

private:
    odaShortcut shortcut;
    odbLoadCase m_loadCase;
};

#endif  // #ifdef odaLoadCaseIntObj_h
