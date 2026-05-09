/* -*- mode: c++ -*- */
#ifndef skcKSketchToolsetStep_h
#define skcKSketchToolsetStep_h
//
// Begin Local Includes
//
#include <modCToolsetStep.h>

//
// Forward Declarations.
//
//
// Class definition
//

class skcKSketchToolsetStep : public modCToolsetStep
{
public:

    // Constructors, Destructor
    skcKSketchToolsetStep(
        modCProcedure* _procedure,
        int _sequence = 0,
        bool (*cb)(modCProcedure*, int) = 0
    );

    ~skcKSketchToolsetStep();


    virtual void Done(modCMethod*);

private:
    modCProcedure* procedure; // 120, 15
    int sequence; // 128, 32
    bool (*callback)(modCProcedure*, int); // 136, 17
};


#endif  // #ifdef skcKSketchToolsetStep_h