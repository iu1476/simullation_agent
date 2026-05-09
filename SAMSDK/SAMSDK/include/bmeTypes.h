/* -*- mode: c++ -*- */
#ifndef bmeTypes_h
#define bmeTypes_h

//
// SECTION: System Includes
//

//
// Begin Local Includes
//
#include <qglobal.h>

#ifdef SAM_FOR_GCH
#include <climits>
#endif
// End local includes

//
// SECTION: Forward declarations
//

//
// SECTION: Type defs
//
typedef unsigned int bmeBitVar;

//
// SECTION: Constants
//

// The following is used in hash tables to indicate an empty bin.
const uint bmeEmptyBin = INT_MAX;

//
// SECTION: Structs
//

// Face
struct bmeFace
{
    bmeBitVar ElementIndex : 29;
    bmeBitVar FaceIndex : 3;
};

// Edgelist data structure
struct bmeEdge
{
    bmeBitVar ElementIndex : 27;
    bmeBitVar FaceIndex : 3;
    bmeBitVar EdgeIndex : 2;
};

//
// SECTION: Enumerations
//

// Type of Edge display
enum bmeEdgeDisplayEnum {
    EdgeOrphan = 1000,
    EdgeFeature,
    EdgeExterior,
    EdgeAll,
    EdgeNone
};

// Type of component (needed in picking)
enum bmeCType {
    BmeNode = 1000,
    BmeEdge,
    BmeFace,
    BmeElement,
    BmeMesh,
    BmeNone
};

enum bmeBeamProfileEnm
{
    bme_BoxBeam = 1,
    bme_PipeBeam,
    bme_CircularBeam,
    bme_RectangularBeam,
    bme_HexagonalBeam,
    bme_TrapezoidalBeam,
    bme_IBeam,
    bme_TBeam,
    bme_LBeam,
    bme_ArbitraryBeam,
    bme_GeneralizedBeam,
    bme_NoneBeamProfile
};

#endif /* bme_Types_h */
