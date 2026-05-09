/* -*- mode: c++ -*- */
#ifndef ifrNsetIntObj_h
#define ifrNsetIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrNsetIntObj
// 
// Description:  Provide python interface to parsed nset keyword
//

// Begin Local Includes

#include <inpKeyword.h>
#include <ifrKeywordIntObj.h>
#include <inpMSetMap.h>

// Forward declarations

// Class definition

class ifrNsetIntObj : public ifrKeywordIntObj
{
public:

    ifrNsetIntObj(const omuShortcut&,
        const inpKeyword& processedKeyword,
        const inpMSetMap& nsets,
        const cowListString& parentContext);
    virtual ~ifrNsetIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    bool IsPartInstanceSet() const;
    bool IsAssemblyInstanceSet() const;
    bool IsSetDefined() const;
    QString SetName() const;
    bool SetIsInternal() const;
    const inpMBaseSet& ConstGetPartInstanceSet() const;
    const inpMBaseSet& ConstGetAssemblyInstanceSet() const;

    virtual omuPrimitive* Copy() const;

private:

    inpMSetMap nsets;
};


#endif  // #ifdef ifrNsetIntObj_h