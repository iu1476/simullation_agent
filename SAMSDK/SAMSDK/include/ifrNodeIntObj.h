/* -*- mode: c++ -*- */
#ifndef ifrNodeIntObj_h
#define ifrNodeIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrNodeIntObj
// 
// Description:  Provide python interface to parsed node keyword
//

// Begin Local Includes

#include <inpKeyword.h>
#include <ifrNsetIntObj.h>
#include <inpCoord.h>

// Forward declarations

// Class definition

class ifrNodeIntObj : public ifrNsetIntObj
{
public:

    ifrNodeIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpCoordMap& nodes,
        const inpMSetMap& nsets,
        const cowListString& parentContext);
    virtual ~ifrNodeIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    virtual omuPrimitive* Copy() const;

    const inpCoordMap& ConstGetCoordMap() const;

private:

    inpCoordMap nodeMap;
};


#endif  // #ifdef ifrNodeIntObj_h