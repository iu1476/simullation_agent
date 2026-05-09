/* -*- mode: c++ -*- */
#ifndef qreKCommandObj_h
#define qreKCommandObj_h

//
// Includes
//


// Begin local includes 

#include <cowListInt.h>
#include <gcuGeomCommandObj.h>

//
// Forward Declarations
//
class qreKQueryClient;
class bmgPickStep;
class brpPickStep;
class brpPickGeomStep;
class brpPickSurfaceStep;
class brpPickVertexStep;
class ftrEvaluatedRep;
class gcuScene;
class gdyDisplayRep;
class omuArguments;
class omuPrimTuple;

//
// Class definition
//

class qreKCommandObj : public gcuGeomCommandObj
{

public:

    // Constructors
    qreKCommandObj();
    virtual ~qreKCommandObj();

    void QueryInstance(QString instName);
    void QueryDistance(gdyHitRecord* hit1, gdyHitRecord* hit2);
    void QueryAngle(gdyHitRecord* hit1, gdyHitRecord* hit2);

    void FindContactPairs(
        int domain,
        cowListString instances,
        double searchTol,
        double extendSelectionAngle
    );

private:
    // Copy constructor with no definition
    qreKCommandObj(const qreKCommandObj&);

    // Operators
    qreKCommandObj& operator=(const qreKCommandObj&);
    bool operator==(const qreKCommandObj&) const;
    bool operator!=(const qreKCommandObj&) const;

private:

    gcuScene* scene; // 608, 76
    qreKQueryClient* client; // 616, 77
    gcuGeomCommandObj* clientCmdObj; // 624, 78 

    // Get the client data
    bool CheckClientData();
    const gdyDisplayRep* GetDisplayRep();
    const ftrEvaluatedRep& GetEvaluatedRep();

    // Send the command 
    void SendCommand(const QString& cmdName, omuArguments& args) const;

};


#endif  // #ifdef qreKCommandObj_h