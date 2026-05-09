/* -*- mode: c++ -*- */
#ifndef omuTempVariable_h
#define omuTempVariable_h

//
// Begin Local Includes
//
#include <QString>

//
// Forward Declarations
//

//
// Class definition
//

class omuTempVariable
{
public:
    // Constructors, Destructor
    omuTempVariable()
        : varname("None") 
    {

    }   // default constructor creates the name None

    omuTempVariable(const QString& name);
    ~omuTempVariable();

    //
    // copy constructor and assignement should only be used if 
    // an extra copy of the same variable is needed.
    //
    omuTempVariable(const omuTempVariable&);
    omuTempVariable& operator =(const omuTempVariable&);

    operator QString() const 
    {
        return varname;
    }

private:
    QString varname;
};


#endif  // #ifdef omuTempVariable_h