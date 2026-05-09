/* -*- mode: c++ -*- */
#ifndef sktKBaseProcedure_h
#define sktKBaseProcedure_h

//
// Begin Local Includes
//
#include <modCPickProcedure.h>


//
// Forward Declarations
//
class modCDialogStep;
class modCStep;
//
// Class definition
//

class sktKBaseProcedure : public modCPickProcedure
{
public:
    // Constructors, Destructor

    sktKBaseProcedure();
    ~sktKBaseProcedure();

protected:

    bool KickoffFirstStep(
        const QString& name,           // step name resource identifier
        modCStep* step = NULL);   // step to execute

    bool KickoffNextStep(const modCStep& step);
    virtual void AddSpecialOptions() {}

private:
    QString firstName; // 1848, 231; 1856, 232
    modCStep* firstStep; // 1864, 233

    modCDialogStep* monitorStep; // 1872, 234
    static bool showWarning;
};

#endif  // #ifdef sktKBaseProcedure_h