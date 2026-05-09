/*   -*- mode: c++ -*-   */
#ifndef shpConnectivityTables_h
#define shpConnectivityTables_h

// Begin local includes
// End local includes
//

class shpOptions;
class utiCoordCont3D;

typedef void (*TangentFuncPtr)(const utiCoordCont3D&, const unsigned int, float*, float*);

class shpConnectivityTables
{
public:
    /// Returns pointer to a table containing number of Nodes per Edge.
    static const int * getNdPerEdgTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing number of Nodes per Face.
    static const int * getNdPerFcTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing number of Integration points per Face.
    static const int * getIpPerFcTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing number of Edges per Face.
    static const int * getEdgPerFcTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing face connectivities
    static const int * getFaceConnTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing Edge connectivities
    static const int * getEdgeConnTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing reverse connectivities
    static const int * getRevConnTblPtr( const shpOptions &opts);

    /// Returns pointer to a table containing face tri's for intersections
    static const int * getFaceTriTblPtr( const shpOptions &opts, int &nTri);

    /// Returns pointer to table of edge mappings from solver id to
    /// face & edge indicies
    static const int * getEdgeMapTblPtr ( const shpOptions &opts );

    /// Returns function ptr for func to compute face tangents
    static TangentFuncPtr getFaceTanFuncPtr( const shpOptions &opts );

};

#endif



