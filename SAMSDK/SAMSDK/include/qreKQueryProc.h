/* -*- mode: c++ -*- */
#ifndef qreKQueryProc_h
#define qreKQueryProc_h

// Begin Local Includes
//
#include <modCPickProcedure.h>

//
// Constants
//
class gdyEditor;
class qreKCommandObj;
class qreKQueryClient;

//
// Class definition
//

class qreKQueryProc : public modCPickProcedure
{
public:
    // Constructors, Destructor
    qreKQueryProc();
    ~qreKQueryProc();

protected:

    virtual void InstallHook(const omuPrimitive*) = 0;
    virtual void StepTerminatedHook(const modCStep&) = 0;

    virtual void AddSpecialOptions() {};

    // Get command object
    qreKCommandObj* GetCommandObject() { return cmdObj; }

    // Check client data
    bool CheckClientData();

    // FeatureList Client etc.
    qreKQueryClient* client; // 1848, 231
    gdyEditor* editor; // 1856, 232

private:

    // Command Object
    qreKCommandObj* cmdObj; // 1864, 233

};

#endif  // #ifdef qreKQueryProc_h