/*   -*- mode: c++ -*-   */
#ifndef aifRawKeyword_h
#define aifRawKeyword_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifRawKeyword.h
//
// Description:  Creates keywords from strings: use ONLY for specialized cases
//   such as: *End (step/instance/assembly), *node/*el print etc.
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>

// Forward declarations

// Class definition

class aifRawKeyword : public akwKeyword
{
public:

    aifRawKeyword(const QString&);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:

    const QString keyword;
};

#endif /* aifRawKeyword_h */