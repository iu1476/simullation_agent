/* -*- mode: c++ -*- */
#ifndef odbTypes_h
#define odbTypes_h

// Begin local includes
#include <odbSequence.h>
#include <cowListInt.h>
#include <cowListListInt.h>
#include <cowListString.h>
#include <cowListFloat.h>
#include <cowListDouble.h>
#include <cowListListFloat.h>
#include <cowListListDouble.h>

class odbSequenceFloat;
class odbSequenceSequenceFloat;
class odbSequenceDouble;
class odbSequenceSequenceDouble;

ODBSEQUENCE_DECL(int,cowListInt,odbSequenceInt);

ODBSEQUENCE_DECL(odbSequenceInt, cowListListInt, odbSequenceSequenceInt);

ODBSEQUENCE_DECL(QString, cowListString, odbSequenceString);

ODBSEQUENCE_DECL(float,cowListFloat,odbSequenceFloatBase);

ODBSEQUENCE_DECL(double,cowListDouble,odbSequenceDoubleBase);

ODBSEQUENCE_DECL(odbSequenceFloat,cowListListFloat,odbSequenceSequenceFloatBase);

ODBSEQUENCE_DECL(odbSequenceDouble,cowListListDouble,odbSequenceSequenceDoubleBase);

COWLIST_DECL(cowListListFloat,odb1DArrayListListListFloat);
ODBSEQUENCE_DECL(odbSequenceSequenceFloat,odb1DArrayListListListFloat,odbSequenceSequenceSequenceFloat);

COWLIST_DECL(cowListListDouble,odb1DArrayListListListDouble);
ODBSEQUENCE_DECL(odbSequenceSequenceDoubleBase,odb1DArrayListListListDouble,odbSequenceSequenceSequenceDouble);

// For command backward compatibility, we need a constructor for odbSequenceDouble
// and odbSequenceSequenceDouble that take their float counterparts as 
// arguments for automatic conversion.  That is why we need these classes

class odbSequenceDouble : public odbSequenceDoubleBase
{
public:
    odbSequenceDouble();
    odbSequenceDouble(const cowListDouble&);
    odbSequenceDouble(const double * array, int arrayLen);
    // This constructor estimates the array with have 'length' items.
    odbSequenceDouble(int size);
    odbSequenceDouble(const odbSequenceFloat&);
    odbSequenceDouble slice( int first, int last ) const;
};

class odbSequenceSequenceDouble : public odbSequenceSequenceDoubleBase
{
public:
    odbSequenceSequenceDouble();
    odbSequenceSequenceDouble( const cowListListDouble& );
    odbSequenceSequenceDouble( const odbSequenceDouble* array, int arrayLen );
    odbSequenceSequenceDouble( int size );
    odbSequenceSequenceDouble( const odbSequenceSequenceFloat& );
    odbSequenceSequenceDouble slice( int firat, int last) const;
};

class odbSequenceFloat : public odbSequenceFloatBase
{
public:
    odbSequenceFloat();
    odbSequenceFloat(const cowListFloat&);
    odbSequenceFloat(const float * array, int arrayLen);
    // This constructor estimates the array with have 'length' items.
    odbSequenceFloat(int size);
    odbSequenceFloat(const odbSequenceDouble&);
    odbSequenceFloat slice(int first, int last) const;
};

class odbSequenceSequenceFloat : public odbSequenceSequenceFloatBase
{
public:
    odbSequenceSequenceFloat();
    odbSequenceSequenceFloat( const cowListListFloat& );
    odbSequenceSequenceFloat( const odbSequenceFloat* array, int arrayLen );
    odbSequenceSequenceFloat( int size );
    odbSequenceSequenceFloat( const odbSequenceSequenceDouble& );
    odbSequenceSequenceFloat slice( int first, int last) const;    
};

#endif // #ifndef odbTypes_h

