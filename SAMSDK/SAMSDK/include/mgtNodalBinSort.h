/* -*- mode: c++ -*- */
#ifndef mgtNodalBinSort_h
#define mgtNodalBinSort_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes

#include <mgtBinSort.h>
#include <omuVarrayInt.h>
#include <omuVarray.h>


//
// Constants
//

//
// Forward declerations
//

class mgtTriangle;
class gsl_Point;

//
// Class definition
//

class mgtCoords
{
public:

    mgtCoords();
    ~mgtCoords();

    void SetCoords(const float x1,
        const float y1,
        const float z1);

    void Copy(const mgtCoords& obj);

    float x, y, z; // 0, 0; 4, 1; 8, 2

};

class mgtCoordsArray
{

public:

    mgtCoordsArray(const uint l = 4);
    ~mgtCoordsArray();

    void AddCoords(const float x,
        const float y,
        const float z);

    uint NumCoords() const { return numCoords; }
    uint Length() const { return length; }
    mgtCoords& GetCoords(const uint i) const { return coords[i]; }

    mgtCoords* coords; // 0, 0

private:

    uint numCoords; // 8, 2
    uint length; // 12, 3
};


class mgtNodalBin : public mgtBin
{
public:

    //
    // Constructors, Destructor
    //
    mgtNodalBin();
    ~mgtNodalBin();

    //
    // Member functions
    //

    void AddData(const uint node_id,
        const uint mesh_id,
        const float x,
        const float y,
        const float z);

    const omuVarrayInt& GetNodeIds() const { return nodeIds; }
    const omuVarrayInt& GetNodeMeshIds() const { return nodeMeshIds; }
    const mgtCoordsArray& GetCoordsData() const { return coordsData; }

    uint NumNodes() const { return nodeIds.Length(); }

protected:

    omuVarrayInt nodeIds; // 8
    omuVarrayInt nodeMeshIds; // 40
    mgtCoordsArray coordsData; // 72

private:

    // not implemented    
    mgtNodalBin(const mgtNodalBin&);
    mgtNodalBin& operator=(const mgtNodalBin&);
    bool operator==(const mgtNodalBin&) const;
    bool operator!=(const mgtNodalBin&) const;
};


class mgtNodalBinSort : public mgtBinSort
{
public:

    //
    // Constructors, Destructor
    //
    mgtNodalBinSort(const uint row_size,
        const double x_min, const double x_max,
        const double y_min, const double y_max,
        const double z_min, const double z_max);

    ~mgtNodalBinSort();

    //
    // Member functions
    //

    void InsertNode(const double x,
        const double y,
        const double z,
        const uint node_id,
        const uint mesh_id) const;

    mgtBin* GetBin(uint ix,
        uint iy,
        uint iz) const;


protected:

    mgtBin* Locate(const double x,
        const double y,
        const double z,
        uint& ix,
        uint& iy,
        uint& iz);

private:


    // given a particular tolerance these variables indicate
    // how many box in each direction we need to visit to cover 
    // the range
    uint idx, idy, idz;

    // not implemented    
    mgtNodalBinSort();
    mgtNodalBinSort(const mgtNodalBinSort&);
    mgtNodalBinSort& operator=(const mgtNodalBinSort&);
    bool operator==(const mgtNodalBinSort&) const;
    bool operator!=(const mgtNodalBinSort&) const;
};

#endif  // #ifdef mgtNodalBinSort_h