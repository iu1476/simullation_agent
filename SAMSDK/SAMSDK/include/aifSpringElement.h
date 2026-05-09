/* -*- mode: c++ -*- */
#ifndef aifSpringElement_h
#define aifSpringElement_h
///////////////////////////////////////////////////////////////////////////////
// File Name: aifSpringElement
// Description: Input file generation class for aifSpringElement
//

// Includes

// Begin local includes
#include <akwKeyword.h>
#include <cowIntTableString.h>
// Forward Declarations
class akwModelInfo;

// Class Definition
class aifSpringElement: public akwKeyword
{
public:
    aifSpringElement(const cowIntTableString &_m1, const QString& elemLabel,
                      const QString& setName);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    QString elemType;
    QString setName;
    const cowIntTableString nodeMap1;
};

#endif /* aifSpringElement_h */
