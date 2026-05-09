/* -*- mode: c++ -*- */
#ifndef smgTypes_h
#define smgTypes_h

//
// Includes
//

// Begin local includes

//
// Typedefs
//

//
// Enumerations
//

enum smgModelSpaceEnum
{
    smg_UndefinedSpace = 0,
    smg_PartSpace,
    smg_AssemblySpace,
    smg_ResultSpace
};

enum smgPrimaryObjectType
{
    smg_Part = 0,
    smg_Assembly,
    smg_DAssembly,
    smg_ODB,
    smg_Sketch,
    smg_INVALID
};

//
// Constants
//


const int smgNumSpaces = smg_ResultSpace + 1;
const float smgDEFAULT_FEATURE_ANGLE = 10.0;

#endif  // #ifdef smg_Types_h
