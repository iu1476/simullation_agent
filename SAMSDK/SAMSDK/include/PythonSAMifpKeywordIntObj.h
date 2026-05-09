/* -*- mode: c++ -*- */
#ifndef PythonSAMifpKeywordIntObj_h
#define PythonSAMifpKeywordIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: PythonSAMifpKeywordIntObj
// 
// Description:  Provide python interface to parsed keyword
//

// Begin Local Includes

#include <inpKeyword.h>
#include <omuInterfaceObj.h>

// Forward declarations

// Class definition

class PythonSAMifpKeywordIntObj : public omuInterfaceObj
{
public:

    PythonSAMifpKeywordIntObj(const inpKeyword& keyword);
    virtual ~PythonSAMifpKeywordIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    omuPrimitive* GetName() const;
    omuPrimitive* GetParameter() const;
    omuPrimitive* GetData() const;
    omuPrimitive* GetSuboptions() const;
    omuPrimitive* GetComments() const;

    static omuPrimitive* Convert(const inpItem&);

    const inpKeyword& ConstGet() const { return m_keyword; }

    virtual omuPrimitive* Copy() const;
    virtual QString FullRepr() const;

protected:

    inpKeyword m_keyword;
};


#endif  // #ifdef PythonSAMifpKeywordIntObj_h