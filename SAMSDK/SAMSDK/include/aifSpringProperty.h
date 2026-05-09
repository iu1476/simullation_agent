/* -*- mode: c++ -*- */
#ifndef aifSpringProperty_h
#define aifSpringProperty_h
///////////////////////////////////////////////////////////////////////////////
// File Name: aifSpringProperty
// Description: Input file generation class for aifSpringProperty
//

// Includes

// Begin local includes
#include <akwKeyword.h>
#include <QString>

// Forward Declarations
class aifModelInfo;

// Class Definition
class aifSpringProperty: public akwKeyword
{
public:
    aifSpringProperty(const QString &kwd, const QString& _propName,
        const int _dof1, const int _dof2, const double _value,
        const QString &_orientName);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    int dof1, dof2;
    double propertyValue;
    QString propName, orientName, keyword;
};

#endif /* aifSpringProperty_h */
