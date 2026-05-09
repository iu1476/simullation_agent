/*   -*- mode: c++ -*-   */
#ifndef aifSmoothDataList_h
#define aifSmoothDataList_h

//
//    Data storage class for use with the surface smoothing options
//    for general contact (Std).
//

// Includes


// Begin local includes
#include <cowList.h>
#include <QString>

// Forward declarations


// Class definition
class aifSmoothData
{
  public:

    aifSmoothData(const QString& origSurf, const QString& newSurf,
	    const QString& origType, const QString& newType,
	    double xa, double ya, double za, double xb, double yb, double zb);
    ~aifSmoothData();

    const QString& OrigSurfName() { return origSurfName; }
    const QString& NewSurfName() { return newSurfName; }
    const QString& OrigType() { return origType; }
    const QString& NewType() { return newType; }
    double GetXa() { return xa; }
    double GetYa() { return ya; }
    double GetZa() { return za; }
    double GetXb() { return xb; }
    double GetYb() { return yb; }
    double GetZb() { return zb; }

    bool operator==(const aifSmoothData&) const;
    bool operator!=(const aifSmoothData&) const;
    aifSmoothData& operator=(const aifSmoothData&);

    // Empty ctor required for cow_List
    aifSmoothData();

  private:

    QString origSurfName, newSurfName;
    QString origType, newType;
    double xa, ya, za;
    double xb, yb, zb;
};


COWLIST_DECL(aifSmoothData, aifSmoothDataList);

#endif
