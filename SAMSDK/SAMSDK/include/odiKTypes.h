/* -*- mode: c++ -*- */
#ifndef odiKTypes_h
#define odiKTypes_h

//
// SECTION: System Includes
//

//
// Begin local includes
//

#include <odiKMaxMinScalar.h>

struct odiKMaxMinVector
{
    odiKMaxMinScalar  xComp;
    odiKMaxMinScalar  yComp;
    odiKMaxMinScalar  zComp;
};

struct odiKMaxMinTensor
{
    odiKMaxMinScalar    comp1;
    odiKMaxMinScalar    comp2;
    odiKMaxMinScalar    comp3;
};

struct odiKWeightedAverageTable
{
    uint  meshNodeIndex;
    float  weight;
    float  value;
};

//
// SECTION: Constants
//

// There needs to be at least 2 pins of each type for extrapolation.
const int  odiKNumBooleanPins = 2;
const int  odiKNumIntegerPins = 2;
const int  odiKNumScalarPins = 6;
const int  odiKNumVectorPins = 2;
const int  odiKNumTensorPins = 2;
const int  odiKNumTensorQuatPins = 2;
const int  odiKNumQuaternionPins = 2;

const int  odiKMaxPins = 6; // maximum from above constants

//
// SECTION: Enumerations
//

enum odiKInitTypeEnm
{
    odiK_InitTypeNone = 0,     // No initialization performed
    odiK_InitTypeZero,         // Initialize to zero
    odiK_InitTypeTrue,         // Initialize booleans to TRUE
    odiK_InitTypeFalse,        // Initialize booleans to FALSE
    odiK_InitTypeNonSensical,  // Initialize for non-sensical values
    odiK_InitTypeNotSupplied   // Initialize for case when values not supplied
};

enum odiKMathOperationEnm
{
    odiK_DIVIDE = 1,
    odiK_MULTIPLY,
    odiK_ADD,
    odiK_SUBTRACT
};

#endif