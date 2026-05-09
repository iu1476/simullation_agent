/* -*- mode: c++ -*- */
#ifndef omuMethodCall_h
#define omuMethodCall_h

//
// Begin Local Includes
//
#include <QString>
//
// Forward Declarations
//
class omuArguments;
//
// Class definition
//

class omuMethodCall
{
public:
    // Constructors, Destructor

    omuMethodCall(
        const QString& object,
        const QString& method,
        const omuArguments& args);

    operator QString() const { return wholeExpression; }

private:
    QString object;
    QString method;
    QString arguments;
    QString wholeExpression;
};


#endif  // #ifdef omuMethodCall_h
