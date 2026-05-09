/* -*- mode: c++ -*- */
#ifndef ddbDatum_h
#define ddbDatum_h

// Includes

// Begin local includes
#include <odiKDatumShortcut.h>

//Forward Declarations 
class ddbDatumCsys;

// Class definition

class ddbDatum
{
public:

    ddbDatum(const odiKDatumShortcut& sc);
    ddbDatum();

    int GetDatumId() const;
    dtuDatumType GetDatumType() const;

    g3dSphere GetExtent() const;
    gslBBox GetBBox() const;

    void TransformData(const gslMatrix& matr);

    ddbDatumCsys CvtDatumCsys() const;

    //
    odiKDatumShortcut Shortcut() const { return shortcut; }

protected:
    odiKDatumShortcut shortcut;

};

#endif // ddbDatum_h