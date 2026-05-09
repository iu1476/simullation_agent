/* -*- mode: c++ -*- */
#ifndef skcKSpotProcedure_h
#define skcKSpotProcedure_h

//
// Begin Local Includes
//
#include <gslPoint.h>
#include <skcKBaseProcedure.h>

//
// Constants
//

//
// Forward declare 
//
class skcKPointStep;
class skcGeom;
//
// Class definition
//

class skcKSpotProcedure : public skcKBaseProcedure
{
public:
    // Constructors, Destructor

    skcKSpotProcedure();
    ~skcKSpotProcedure();

protected:
    //
    // Required virtuals from the base class.
    //
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:
    skcKPointStep* s1; // 1880, 235
    //memeber function
    void AddConstraints()const;
    bool IsCenterVertex(const skcGeom* geom, int vertexId)const;
};


#endif  // #ifdef skcKSpotProcedure_h