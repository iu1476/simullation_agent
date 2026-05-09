/* -*- mode: c++ -*- */
#ifndef mgtCommandObj_h
#define mgtCommandObj_h

//
// Includes
//
// Begin local includes 

#include <gmeSymConst.h>
#include <cowListString.h>
#include <cowListInt.h>
#include <cowMapInt2ListInt.h>
#include <rgnKMapInt2ListTuple.h>
#include <gcuGeomCommandObj.h>
#include <gcuPositionArray.h>
#include <rgnCTypes.h>


//
// Forward Declarations
//
class gdyCompositeHitSet;
class gdyHitRecord;
class omuArguments;
class rgnFGeomSet;
class rgnFMeshSet;
class rgnFSet;
class gslPoint;
class dtuDatum;
class ftrPrimaryObject;
class rgnKSelectRegionStep;

//
// Constants
//


//
// Class definition
//

class mgtCommandObj : public gcuGeomCommandObj
{

public:
    // Constructors
    // 
    // Create a command object using base name, part name is needed only if the 
    // bas type is part since we can have more than one part in the model.
    mgtCommandObj();

    // Copy constructor with no definition
    mgtCommandObj(const mgtCommandObj&);

    virtual ~mgtCommandObj();

    // Methods

    void SendRegionCommand(rgnKSelectRegionStep* select_step);

    void FlipNormal(const gdyHitRecord* refHit);

    void FlipNormal(const QString& tmpObjString, const QString& elemSelString);


    void FlipTangent();
    bool SendMeshProximity();

    // Operators
    mgtCommandObj& operator=(const mgtCommandObj&);
    bool operator==(const mgtCommandObj&) const;
    bool operator!=(const mgtCommandObj&) const;

    // Member functions

private:

    gcuGeomCommandObj* clientCmdObj; // 608, 76;

    const ftrPrimaryObject* primObj; // 616, 77

    // Get the client command object
    bool GetClientCmdObj();

    // Send the command 
    void SendCommand(const QString& cmdName, omuArguments& args) const;

    QString getValueFromCommand(const QString& cmd);

};


#endif  // #ifdef mgtCommandObj_h