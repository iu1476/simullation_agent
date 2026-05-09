/* -*- mode: c++ -*- */
#ifndef ifrElsetIntObj_h
#define ifrElsetIntObj_h

// Begin Local Includes

#include <inpKeyword.h>
#include <ifrKeywordIntObj.h>
#include <inpMSetMap.h>

// Forward declarations

// Class definition

class ifrElsetIntObj : public ifrKeywordIntObj
{
public:

    ifrElsetIntObj(const omuShortcut&, const inpKeyword& processedKeyword, const inpMSetMap& elsets, const cowListString& parentContext);
    virtual ~ifrElsetIntObj();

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

    inpMSetMap elsets;
};

#endif  // #ifdef ifrElsetIntObj_h