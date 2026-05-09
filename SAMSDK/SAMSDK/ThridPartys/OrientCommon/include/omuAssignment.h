/* -*- mode: c++ -*- */
#ifndef omuAssignment_h
#define omuAssignment_h

//
// Begin Local Includes
//
#include <QString>

//
// Forward Declarations
//
class omuTempVariable;
//
// Class definition
//

class omuAssignment
{
public:
    // Constructors, Destructor
    omuAssignment(const QString& lhs, const QString& rhs);
    omuAssignment(const char* lhs, const QString& rhs);
    omuAssignment(const omuTempVariable& var, const QString& rhs);

    operator QString () const { return assignString; }

private:
    QString lhs; // 0, 0; 8, 1
    QString rhs; // 16, 2; 24, 3
    QString assignString; // 32, 4; 40, 5
};

#endif  // #ifdef omuAssignment_h