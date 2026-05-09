/* -*- mode: c++ -*- */
#ifndef omuSquareBracket_h
#define omuSquareBracket_h

//
// Begin Local Includes
//
#include <QString>
#include <omuPrimString.h>
#include <omuPrimEnum.h>

//
// Forward Declarations
//
class omuArguments;
//
// Class definition
//

class omuSquareBracket
{
  public:
    // Constructors, Destructor

    omuSquareBracket(const QString &key)
    {
        expression.append("[");
        expression.append(omuPrimString(key).AsString());
        expression.append("]");
    }

    omuSquareBracket(int key)
    {
        expression.append("[");
        expression.append(QString::number(key));
        expression.append("]");
    }

    omuSquareBracket(omuPrimEnumBase &key)
    {
        expression.append("[");
        expression.append(key.GetString());
        expression.append("]");
    }

    operator QString () const { return expression; }

private:
    QString expression;
};


#endif  // #ifdef omu_SquareBracket_h
