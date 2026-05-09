/*   -*- mode: c++ -*-   */
#ifndef aifComment_h
#define aifComment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifComment.h
//
// Description:  Creates a v5 comment.  The comment can have newlines embedded
//               it it.  The comment should not contain **, even after an
//               embedded newline.  The class will add the ** automatically.
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>

// Forward declarations

// Class definition

class aifComment : public akwKeyword
{
public:

    aifComment(const QString&);

    virtual void Write(QTextStream&) const;

    virtual akwKeyword* Copy() const;
    // set splitLongLines to split long lines at the 79 char boundary or nearest
    //  word within 15 chars from end.
    bool splitLongLines;

private:

    const QString message;
};

#endif /* aifComment_h */