/* -*- mode: c++ -*- */
#ifndef  cmdCKerBase_h
#define  cmdCKerBase_h

//
// Forward Declarations
//

class cmdCKerBase;
class QString;
class omuPrimTuple;

//
// Includes
//
// Begin local includes

#include <ipcArchitecture.h>
#include <cowListString.h>

#define CMDC_PYTHON_COMMAND_MSG         ((TYP_FAC_Job_cmd_srvr << 16) | 0x0003)
#define CMDC_PYTHON_CLI_CMD_MSG         ((TYP_FAC_Job_cmd_srvr << 16) | 0x0002)
#define CMDC_COMMAND_REPLY_MSG          ((TYP_FAC_Job_cmd_clnt << 16) | 0x0001)

#define CMDC_SOFT_INTERRUPT_MSG         ((TYP_FAC_Job_cmd_srvr << 16) | 0x0004)

#define CMDC_SET_TRIGGER_MSG            ((TYP_FAC_Job_cmd_srvr << 16) | 0x0005)
#define CMDC_SET_TRIGGER_REPLY_MSG      ((TYP_FAC_Job_cmd_clnt << 16) | 0x0006)


// ML stands for MultiLine
#define CMDC_ML_COMMAND_MSG             ((TYP_FAC_Job_cmd_srvr << 16) | 0x0007)
#define CMDC_ML_COMMAND_REPLY_MSG       ((TYP_FAC_Job_cmd_clnt << 16) | 0x0008)

/* Messages used by the Macro Manager  (MCR stands for MaCRo) */
// Delete macro
#define CMDC_DEL_MCR                    ((TYP_FAC_Job_cmd_srvr << 16) | 0x0009)
#define CMDC_DEL_MCR_REPLY              ((TYP_FAC_Job_cmd_clnt << 16) | 0x000A)
// Start recording macro
#define CMDC_REC_MCR                    ((TYP_FAC_Job_cmd_srvr << 16) | 0x000B)
#define CMDC_REC_MCR_REPLY              ((TYP_FAC_Job_cmd_clnt << 16) | 0x000C)
// Stop recording macro
#define CMDC_STOP_REC_MCR               ((TYP_FAC_Job_cmd_srvr << 16) | 0x000D)
#define CMDC_STOP_REC_MCR_REPLY         ((TYP_FAC_Job_cmd_clnt << 16) | 0x000E)
// Run macro
#define CMDC_RUN_MCR                    ((TYP_FAC_Job_cmd_srvr << 16) | 0x000F)
#define CMDC_RUN_MCR_REPLY              ((TYP_FAC_Job_cmd_clnt << 16) | 0x0010)
// Get list of existing macros macro
#define CMDC_MCR_LST                    ((TYP_FAC_Job_cmd_srvr << 16) | 0x0011)
#define CMDC_MCR_LST_REPLY              ((TYP_FAC_Job_cmd_clnt << 16) | 0x0012)

/* Messages used to return getInput/getInputs/getWarning value(s) */
#define CMDC_INPUT_VALUE_MSG            ((TYP_FAC_Job_cmd_srvr << 16) | 0x0020)
#define CMDC_INPUT_VALUES_MSG           ((TYP_FAC_Job_cmd_srvr << 16) | 0x0021)
#define CMDC_GUITEST_ACTIVE_MSG         ((TYP_FAC_Job_cmd_srvr << 16) | 0x0022)
#define CMDC_STOP_VALUE_MSG             ((TYP_FAC_Job_cmd_srvr << 16) | 0x0023)
#define CMDC_WARNING_REPLY_VALUE_MSG    ((TYP_FAC_Job_cmd_srvr << 16) | 0x0024)
#define CMDC_PYTHON_COMMAND_NOREPLAY_MSG ((TYP_FAC_Job_cmd_srvr << 16) | 0x0025)
#define CMDC_LICENSE_REPLY_VALUE_MSG    ((TYP_FAC_Job_cmd_srvr << 16) | 0x0026)


#define CMDC_EVAL_COMMAND_MSG             ((TYP_FAC_Job_cmd_srvr << 16) | 0x0027)
#define CMDC_EVAL_COMMAND_REPLY_MSG       ((TYP_FAC_Job_cmd_clnt << 16) | 0x0014)

//
// Class definition - cmdCKerBase
//

// This class should never be allocated
// However we still need the derivation to avoid generation of global delete
// symbols
class cmdCKerBase_MessageMethods
{
public:
    // destructor

    virtual
        ~cmdCKerBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

    virtual int
        SendCommand(const  void*) = 0;

    virtual int
        EvalCommand(const  void*) = 0;

    virtual int
        SendCliCommand(const  void*) = 0;

    virtual int
        SendMultiLineCommand(const  void*) = 0;

    virtual int
        SetTrigger(const  void*) = 0;

    virtual int
        SoftInterrupt(const  void*) = 0;

    virtual int
        DeleteMacro(const  void*) = 0;

    virtual int
        StartRecordingMacro(const  void*) = 0;

    virtual int
        StopRecordingMacro(const  void*) = 0;

    virtual int
        RunMacro(const  void*) = 0;

    virtual int
        GetMacroList(const  void*) = 0;

    virtual int
        InputValue(const  void*) = 0;

    virtual int
        InputValues(const  void*) = 0;

    virtual int
        WarningReplyValue(const  void*) = 0;

    virtual int
        LicenseReplyValue(const  void*) = 0;

    virtual int
        GuiTestActive(const  void*) = 0;

    virtual int
        StopValue(const  void*) = 0;

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cmdCKerBase_MessageMethods();

private:

    // copy and assignment not provided

    cmdCKerBase_MessageMethods(
        const cmdCKerBase_MessageMethods&
    );                            // explicitly not provided

    cmdCKerBase_MessageMethods&
        operator = (
            const cmdCKerBase_MessageMethods&
            );                            // explicitly not provided
};

// This class should never be allocated
// Need mem methods to avoid global delete generation
class cmdCKerBase_ReturnMethods
{
public:

    // destructor

    virtual ~cmdCKerBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cmdCKerBase_ReturnMethods();

    //
    //  Virtual method declarations for role methods 
    //  that issue/process replies .
    //

    virtual int
        CommandReply(
            const void*
        ) = 0;

    virtual int
        EvalCommandReply(
            const void*
        ) = 0;

    virtual int
        MultiLineCommandReply(
            const void*
        ) = 0;

    virtual int
        SetTriggerReply(const void*) = 0;

    virtual int
        DeleteMacroReply(const  void*) = 0;

    virtual int
        StartRecordingMacroReply(const  void*) = 0;

    virtual int
        StopRecordingMacroReply(const  void*) = 0;

    virtual int
        RunMacroReply(const  void*) = 0;

    virtual int
        GetMacroListReply(const  void*) = 0;

private:

    // copy and assignment not provided

    cmdCKerBase_ReturnMethods(
        const cmdCKerBase_ReturnMethods&
    );                                         // explicitly not provided

    cmdCKerBase_ReturnMethods&
        operator = (
            const cmdCKerBase_ReturnMethods&
            );                                         // explicitly not provided

};
class cmdCKerBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*cmdCKerBase_h*/
