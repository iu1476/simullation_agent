/* -*- mode: c++ -*- */
#ifndef gfwOdbFileSelectionCmd_h
#define gfwOdbFileSelectionCmd_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuTempVariable.h>
#include <gfwSwitchModuleProcessor.h>

//
// SECTION: Forward Declarations
//
class gfwOpenOdbMonitor;
class cmdGCommandDoneCB;

//
// Command name strings, these can change to accomodate new styles
// without changing the functional mapping
//

#define OdbCmd_OpenOdb                  "openOdb"

//
// SECTION: Class definition
//

class gfwOdbFileSelectionCmd : public gfwSwitchModuleProcessor
{
  public:
    // Constructors, Destructor
    gfwOdbFileSelectionCmd();
    ~gfwOdbFileSelectionCmd();

    void OpenOdb(QString fileName, gfwOpenOdbMonitor *cmdCallback = 0, bool readOnly=true);
    // If a non-zero cmdG_CommandDoneCB is passed in, us it to send the command

private:
    virtual void OnSwitchCompletion(bool sucess, bool newType);

    omuTempVariable odbVar; // 8
    QString odbVarName; // 23, 3; 32, 4
    QString fileName; // 40, 5; 48, 6
    gfwOpenOdbMonitor* cmdCB; // 56, 7
    bool readOnlyFlag; // 64, 64
};

#endif  // #ifdef gfwOdbFileSelectionCmd_h
