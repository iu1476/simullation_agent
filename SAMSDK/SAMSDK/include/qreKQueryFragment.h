/* -*- mode: c++ -*- */
#ifndef qreKQueryFragment_h
#define qreKQueryFragment_h

//
// Begin Local Includes
//

#include <ftrPrimaryObjFragment.h>
#include <ftrPrimaryObjShortcut.h>

//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;
class ftrPrimaryObject;
class brpGeomSeqIntObj;
class brpSurfSeqIntObj;
class mesSeqIntObj;
class mesSurfSeqIntObj;

//
// Constants
//

//
// Class definition
//

class qreKQueryFragment : public ftrPrimaryObjFragment
{
public:
    // Constructors, Destructor

    qreKQueryFragment();
    ~qreKQueryFragment();

    omuPrimitive* QueryCoordinates(omuArguments&);
    omuPrimitive* QueryDistance(omuArguments&);
    omuPrimitive* QueryAngle(omuArguments&);
    omuPrimitive* QueryPosition(omuArguments&);
    omuPrimitive* QueryLength(omuArguments&);
    omuPrimitive* QueryArea(omuArguments&);
    omuPrimitive* QueryVolume(omuArguments&);
    omuPrimitive* QueryCurvature(omuArguments&);
    omuPrimitive* QueryPerimeter(omuArguments&);
    omuPrimitive* QueryCentroid(omuArguments&);
    omuPrimitive* QueryProperties(omuArguments&);
    omuPrimitive* QueryMeshProximity(omuArguments&);


    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:

    bool CheckClientData();

    ftrPrimaryObject* _primaryObj; // 640, 80
    ftrPrimaryObjShortcut _primaryObjShortcut; // 648, 81
};


#endif  // #ifdef qreKQueryFragment_h