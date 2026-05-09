/* -*- mode: c++ -*- */
#ifndef prtKOpenProcedure_h
#define prtKOpenProcedure_h

//
// Begin Local Includes
//
#include <prtKPartProcedure.h>
#include <cowListString.h>
#include <cowListUint.h>
//
// Forward Declarations
//
class modCDialogStep;

//
// Class definition
//

class prtKOpenProcedure : public prtKPartProcedure
{
public:
    // Constructors, Destructor
    prtKOpenProcedure();
    ~prtKOpenProcedure();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:
    modCDialogStep* partIdStep; // 1848, 231
    int partId; // 1856, 464
    cowListString partNames; // 1864 
    cowListUint   partIds; // 1896
};

#endif  // #ifdef prtKOpenProcedure_h