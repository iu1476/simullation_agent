/*   -*- mode: c++ -*-   */
#ifndef inpCoord_h
#define inpCoord_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpCoord
//
// Description:
//

// Includes

// Forward declarations
class aioostream;
class inpCoordMap;

// Begin local includes
#include <inpMIdMap.h>
#include <cowMap.h>
#include <QString>
#include <cowIntTable.h>
#include <gslMatrix.h>

// Class definition

struct inpCoord
{
    bool coordinatesDefined;
    double x;
    double y;
    double z;

    // optional normal vector: needed for elements with rotational
    // degrees of freedom.  Given in terms of direction cosines (can
    // be thought of as components of a unit length vector)
    double nx, ny, nz;

    inpCoord() 
    {
        x = y = z = 0.0; 
        nx = ny = nz = 0.0;
        coordinatesDefined = true;
    }
    static void CylindricalConversion(double&, double&);
    static void SphericalConversion(double&, double&, double&);
    static void DifferentialCylindricalConversion(double x, double y,
        double& dx, double& dy);
    static void DifferentialSphericalConversion(double x, double y, double z,
        double& dx, double& dy, double& dz);
    void Cylindrical2Rectangular();
    void Spherical2Rectangular();
    void ZeroSmallerThanTolerance();
    void Transform(const gslMatrix&);
    void NormalizePlusRotate(const gslMatrix&);
    void AttachNormalComponents(double, double, double);
};

COWCOW_DECL(inpCoordMap);
COWMAP_SORTED_ITER_DECL(QString, inpCoordMapCOW, inpMapString2CoordMap);

COWINTTABLE_SORTED_ITER_DECL(inpCoord, inpMapInt2Coord);

COWCOW_DECL(inpMapInt2Coord);

class inpCoordMap
{
public:

    inpCoordMap();

    const inpCoordMap& ConstGet(const QString& instanceName) const {
        return instanceMap.ConstGet(instanceName).ConstGet();
    }
    inpCoord ConstGet(int i) const;

    inpCoord ConstGet(int i, const inpCoord& x) const;

    bool Remove(int i) { return map.Get().Remove(LocalID(i)); }

    inpCoordMap& Get(const QString& instanceName) {
        return instanceMap.Get(instanceName).Get();
    }

    inpMapInt2Coord ConstGet() const;

    void Insert(const QString& instanceName, const inpCoordMap& cmap) {
        instanceMap.Insert(instanceName, cmap);
    }
    void Insert(int i, const inpCoord& coord) {
        map.Get().Insert(LocalID(i), coord);
    }

    bool IsMember(const QString& instanceName) const {
        return instanceMap.IsMember(instanceName);
    }
    bool IsMember(int i) const {
        return map.ConstGet().IsMember(LocalID(i));
    }

    void Transform(const gslMatrix&);
    void Print(aioostream&) const;
    void ChangeInstanceName(const QString& from, const QString& to);
    int Count() const;

    cowListString Instances() const;
    inpMIdMap Renumber(int start = 1, bool noRenumber = false);
    gslMatrix ConstGetTransformation() const { return transformation; }
    gslMatrix& GetTransformation() { return transformation; }

private:

    inpMapInt2CoordCOW map;
    gslMatrix transformation;
    cowIntTableInt global2Local;
    int LocalID(int globalID) const;
    inpMapString2CoordMap instanceMap;
};

#endif /* inpVisitor_h */
