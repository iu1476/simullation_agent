/* -*- mode: c++ -*- */
#ifndef ifrElementIntObj_h
#define ifrElementIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifr_ElementIntObj
// 
// Description:  Provide python interface to parsed element keyword
//

// Begin Local Includes

#include <inpKeyword.h>
#include <ifrElsetIntObj.h>
#include <inpElement.h>

// Forward declarations

// Class definition

class ifrElementIntObj : public ifrElsetIntObj
{
public:

    ifrElementIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpElementMap& elements,
        const inpMSetMap& elsets,
        const cowListString& parentContext);
    virtual ~ifrElementIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    virtual omuPrimitive* Copy() const;

    const inpElementMap& ConstGetElementMap() const;

private:

    inpElementMap elemMap;
};


#endif  // #ifdef ifr_ElementIntObj_h