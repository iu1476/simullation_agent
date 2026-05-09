/* -*- mode: c++ -*- */
#ifndef ifrKeywordIntObj_h
#define ifrKeywordIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrKeywordIntObj
// 
// Description:  Provide python interface to parsed keyword
//

// Begin Local Includes

#include <inpKeyword.h>
#include <omuInterfaceObj.h>

// Forward declarations
class omuArguments;

// Class definition

class ifrKeywordIntObj : public omuInterfaceObj
{
public:

    ifrKeywordIntObj(const omuShortcut&, const inpKeyword& processedKeyword, const cowListString& context);
    virtual ~ifrKeywordIntObj();

    static const char* TypeName();  // Used for dynamic typing.

    omuPrimitive* _toString(omuArguments& args);
    omuPrimitive* GetName() const;
    omuPrimitive* GetParameter() const;
    omuPrimitive* GetData() const;
    omuPrimitive* GetFileName() const;
    omuPrimitive* GetLineNumber() const;
    omuPrimitive* GetComments() const;
    omuPrimitive* GetUserAnnotation();
    omuPrimitive* GetCAEAnnotation();
    virtual omuPrimitive* GetSuboption() const;

    static omuPrimitive* Convert(const inpItem&);

    const inpKeyword& ConstGet() const { return keyword; }

    virtual omuPrimitive* Copy() const;

    virtual QString FullRepr() const;

    virtual QString AsString(int depth = 0) const;

private:
    void parseComment(const QString&);

protected:

    cowListString context; // Placement in instance heirarchy
    inpKeyword keyword; // 616

    bool m_isCommentParsed; // 760
    QString m_userAnnotation; // 768
    inpKeyword m_caeAnnotation; // 784
};


#endif  // #ifdef ifrKeywordIntObj_h
