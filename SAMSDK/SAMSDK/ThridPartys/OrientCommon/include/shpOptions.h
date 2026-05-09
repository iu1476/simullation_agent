/*   -*- mode: c++ -*-   */
#ifndef shpOptions_h
#define shpOptions_h

// Begin local includes
#include <utlLongKey.h>
// End local includes

    // Shape keys
#define SHP_SHAPE_FIRST 1
#define SHP_SHAPE_POINT 1
#define SHP_SHAPE_LINE 	2
#define SHP_SHAPE_TRI   3
#define SHP_SHAPE_QUAD  4
#define SHP_SHAPE_TETRA 5
#define SHP_SHAPE_HEX  	6
#define SHP_SHAPE_PRISM 7
#define SHP_SHAPE_ARS	8
#define SHP_SHAPE_PYRAM	9
#define SHP_SHAPE_LAST  9

    // Gauss point keys
#define SHP_GAUSS_FIRST 10
#define SHP_GAUSS_1PT  	10
#define SHP_GAUSS_2PT  	11
#define SHP_GAUSS_3PT  	12
#define SHP_GAUSS_4PT  	13
#define SHP_GAUSS_6PT   14
#define SHP_GAUSS_8PT  	15
#define SHP_GAUSS_9PT  	16
#define SHP_GAUSS_12PT  17
#define SHP_GAUSS_14PT  18
#define SHP_GAUSS_15PT  19
#define SHP_GAUSS_18PT  20
#define SHP_GAUSS_27PT  21
#define SHP_GAUSS_5PT   22
#define SHP_GAUSS_11PT  23
#define SHP_GAUSS_LAST  23
//keep FIRST, LAST & GAUSS_INTS consistent with keys!
const int SHP_GAUSS_INTS[] = { 1,2,3,4,6,8,9,12,14,15,18,27,5,11 };
     
    // Node keys
#define SHP_NODE_FIRST 30
#define SHP_NODE_1  30
#define SHP_NODE_2  31
#define SHP_NODE_3  32
#define SHP_NODE_4  33
#define SHP_NODE_5  34
#define SHP_NODE_6  35
#define SHP_NODE_8  36
#define SHP_NODE_9  37
#define SHP_NODE_10 38
#define SHP_NODE_12 39
#define SHP_NODE_15 40
#define SHP_NODE_18 41
#define SHP_NODE_20 42
#define SHP_NODE_24 43
#define SHP_NODE_27 44
#define SHP_NODE_LAST 44
//keep FIRST, LAST & NODE_INTS consistent with keys!
const int SHP_NODE_INTS[] = { 1,2,3,4,5,6,8,9,10,12,15,18,20,24,27 };

    // Type keys
#define SHP_TYPE_NORMAL	        50
#define SHP_TYPE_GASKET	        51
#define SHP_TYPE_AXISYMMETRIC   52
#define SHP_TYPE_MODIFIED       53
#define SHP_TYPE_SEGMENT        54
#define SHP_TYPE_REVOLVED       55
#define SHP_TYPE_CYLINDER       56
#define SHP_TYPE_INFINITE       57
#define SHP_TYPE_NODAL          58
#define SHP_TYPE_TWISTED        59
#define SHP_TYPE_RIGID          60
#define SHP_TYPE_INTERNAL       61
#define SHP_TYPE_SURFACE        62
#define SHP_TYPE_HAS_NO_RESULTS 63
#define SHP_TYPE_INTERACTION    64
#define SHP_TYPE_CAXA           65
#define SHP_TYPE_CYLINDRICAL    66
#define SHP_TYPE_EXTRUDES       67
#define SHP_TYPE_PERMUTED       68
#define SHP_TYPE_PSI            69
#define SHP_TYPE_COHESIVE	70
#define SHP_TYPE_CONTINUUM_SHELL 71
#define SHP_TYPE_FRAME          72
#define SHP_TYPE_EULERIAN       73
#define SHP_TYPE_COMPOSITE_SOLID 74

    // Spatial keys
#define SHP_SPATIAL_2D 80
#define SHP_SPATIAL_3D 81

    // CAXA-SAXA mode & Composite Solid stack direction keys
#define SHP_MODE_FIRST 90
#define SHP_MODE_1 90
#define SHP_MODE_2 91
#define SHP_MODE_3 92
#define SHP_MODE_4 93
#define SHP_MODE_LAST 93
const int SHP_MODE_INTS[] = { 1,2,3,4 };

    // Graphics types are shape specific and use 100+
#define SHP_GR_POINT_REFNODE   100
#define SHP_GR_POINT_PARTICLE  101
#define SHP_GR_POINT_DASHPOT   102
#define SHP_GR_POINT_SPOTWELD  103
#define SHP_GR_POINT_ROTARYI   104
#define SHP_GR_POINT_HEATCAP   105
#define SHP_GR_POINT_MASS      106
#define SHP_GR_POINT_DRAG      107
#define SHP_GR_POINT_DCOUP     108
#define SHP_GR_POINT_SPRING    109
#define SHP_GR_POINT_CONNECTOR 110
#define SHP_GR_POINT_ALL 111

#define SHP_GR_LINE_BEAM       100
#define SHP_GR_LINE_PIPE       101
#define SHP_GR_LINE_ELBOW      102
#define SHP_GR_LINE_CONNECTOR  103
#define SHP_GR_LINE_SPRING     104
#define SHP_GR_LINE_DASHPOT    105
#define SHP_GR_LINE_GAP        106
#define SHP_GR_LINE_JOINT      107
#define SHP_GR_LINE_ALLOW_EXT  108


class shpOptions
{
public:
    shpOptions( const LongKey &key );
    ~shpOptions() {};

    bool IsType( int typ )const { return shapeKey.hasBit(typ); }
    int  Shape() const { return shapeShape; }
    int  NumNodes() const { return numNodes; }
    int  NumIntPnts() const { return numIntPnts; }
    int  Mode() const { return shapeMode; }
    bool Is2D() const { return is2D; }
    const LongKey& ShapeKey() const { return shapeKey; }

private:
    int  shapeShape; // 0, 0
    int  numNodes; // 4, 1
    int  numIntPnts; // 8, 2
    int  shapeMode; // 12, 3
    bool is2D; // 16, 16
    LongKey shapeKey; // 20
};


#endif



