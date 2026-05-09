/* -*- mode: c++ -*- */
#ifndef mgtBinSort_h
#define mgtBinSort_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes
#include <qglobal.h>
//
// Constants
//

//
// Forward declerations
//


//
// Class definition
//

class mgtBin
{
public:

    //
    // Constructors, Destructor
    //
    mgtBin();
    virtual ~mgtBin();

    //
    // Member functions
    //


protected:

private:

    // not implemented    
    mgtBin(const mgtBin&);
    mgtBin& operator=(const mgtBin&);
    bool operator==(const mgtBin&) const;
    bool operator!=(const mgtBin&) const;
};


class mgtBinSort
{
public:

    //
    // Constructors, Destructor
    //
    mgtBinSort(const uint row_size,
        const double x_min, const double x_max,
        const double y_min, const double y_max,
        const double z_min, const double z_max);

    virtual ~mgtBinSort();

    //
    // Member functions
    //

    mgtBin* FindBin(const uint id) const { return grid[id]; }

    uint  GetBinId(const uint ix,
        const uint iy,
        const uint iz) const;

    uint  GetBinId(const double x,
        const double y,
        const double z,
        uint& ix,
        uint& iy,
        uint& iz) const;

    uint RowSize() const { return rowSize; }
    uint GridSize() const { return gridSize; }


protected:

    uint rowSize; // 8, 2
    uint layerSize; // 12, 3
    uint gridSize; // 16, 4

    double xmin, xmax, ymin, ymax, zmin, zmax; // 24, 3; 32, 4; 40, 5; 48, 6; 56, 7; 64, 8
    double dx, dy, dz; // 72, 9; 80, 10; 88, 11

    // inverse of dx, dy, dz - so can multiply instead of divide
    double invDx, invDy, invDz; // 96, 12; 104, 13; 112, 14

    mgtBin** grid; // 120, 15

    bool cnstX, cnstY, cnstZ; // 128, 128; 129, 129; 130, 130

    virtual mgtBin* Locate(const double x,
        const double y,
        const double z,
        uint& ix,
        uint& iy,
        uint& iz);

    virtual mgtBin* GetBin(uint ix,
        uint iy,
        uint iz) const;

    uint GetDirectionPos(const double x,
        const double x_min,
        const double inv_x) const;

private:

    // not implemented    
    mgtBinSort();
    mgtBinSort(const mgtBinSort&);
    mgtBinSort& operator=(const mgtBinSort&);
    bool operator==(const mgtBinSort&) const;
    bool operator!=(const mgtBinSort&) const;
};


#endif  // #ifdef mgtBinSort_h