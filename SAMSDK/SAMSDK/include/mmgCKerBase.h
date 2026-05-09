/* -*- mode: c++ -*- */

#ifndef mmgCKerBase_h
#define mmgCKerBase_h

//
// Includes
//
// Begin local includes
#include <ipcArchitecture.h>

//
// Forward Declarations
//
class mmgCKerBase;

//
// Define message ids.
//
// messages
//#define MMGC_RENDERER_READY_MSG       ((TYP_FAC_Job_mmg_srvr << 16) | 0x002)

//
// Messages to support modes in the KER
//
// INSTALL_MODE_MSG: sent when a mode is installed inthe KER
// CANCEL_MODE_MSG : send when the mode in the KER should be canceled.
// MODE_STATE_CHANGE_MSG : sent when the mode should change state 
//           ie. backup, suspend, resume, step terminated.
// STEP_STATE_CHANGE_MSG : sent when the step should change state 
//           ie.value changed, Method Done.
// DIRECT_MANIP_MSG : sent when the pointer position changes.
// OPTION_CB_MSG : sent when the option button is activated
#define MMGC_INSTALL_MODE_MSG       ((TYP_FAC_Job_mmg_srvr << 16) | 0x0020)
#define MMGC_CANCEL_MODE_MSG        ((TYP_FAC_Job_mmg_srvr << 16) | 0x0021)
#define MMGC_MODE_STATE_CHANGE_MSG  ((TYP_FAC_Job_mmg_srvr << 16) | 0x0022)
#define MMGC_STEP_STATE_CHANGE_MSG  ((TYP_FAC_Job_mmg_srvr << 16) | 0x0023)
//#define MMGC_DIRECT_MANIP_MSG       ((TYP_FAC_Job_mmg_srvr << 16) | 0x0024)
#define MMGC_OPTION_CB_MSG          ((TYP_FAC_Job_mmg_srvr << 16) | 0x0025)
#define MMGC_CHECK_BAILOUT_MSG      ((TYP_FAC_Job_mmg_srvr << 16) | 0x0026)
#define MMGC_BG_COLOR_MSG           ((TYP_FAC_Job_mmg_srvr << 16) | 0x0027)
#define MMGC_EXECUTE_PICK_MSG       ((TYP_FAC_Job_mmg_srvr << 16) | 0x0030)
#define MMGC_SUSPEND_PICK_MSG       ((TYP_FAC_Job_mmg_srvr << 16) | 0x0031)
#define MMGC_RESUME_PICK_MSG        ((TYP_FAC_Job_mmg_srvr << 16) | 0x0032)
#define MMGC_CANCEL_PICK_MSG        ((TYP_FAC_Job_mmg_srvr << 16) | 0x0033)
#define MMGC_REEXECUTE_PICK_MSG     ((TYP_FAC_Job_mmg_srvr << 16) | 0x0034)
#define MMGC_END_PICKING_MSG        ((TYP_FAC_Job_mmg_srvr << 16) | 0x0035)
#define MMGC_CLEAR_PICK_STACK_MSG   ((TYP_FAC_Job_mmg_srvr << 16) | 0x0036)
#define MMGC_EXECUTE_LOOP_PICK_MSG  ((TYP_FAC_Job_mmg_srvr << 16) | 0x0037)
#define MMGC_EXECUTE_ORDERED_PICK_MSG ((TYP_FAC_Job_mmg_srvr << 16) | 0x0038)
#define MMGC_EXECUTE_SKETCH_MSG     ((TYP_FAC_Job_mmg_srvr << 16) | 0x0040)
#define MMGC_SUSPEND_SKETCH_MSG     ((TYP_FAC_Job_mmg_srvr << 16) | 0x0041)
#define MMGC_RESUME_SKETCH_MSG      ((TYP_FAC_Job_mmg_srvr << 16) | 0x0042)
#define MMGC_CANCEL_SKETCH_MSG      ((TYP_FAC_Job_mmg_srvr << 16) | 0x0043)
#define MMGC_END_SKETCHING_MSG      ((TYP_FAC_Job_mmg_srvr << 16) | 0x0044)
#define MMGC_CLEAR_SKETCH_STACK_MSG ((TYP_FAC_Job_mmg_srvr << 16) | 0x0045)
#define MMGC_DEACTIVATE_SKETCHING_MSG ((TYP_FAC_Job_mmg_srvr << 16) | 0x0046)

// Replies
#define MMGC_BAILOUT_REPLY            ((TYP_FAC_Job_mmg_clnt << 16) | 0x0001)
#define MMGC_MODE_STATE_CHANGE_REPLY  ((TYP_FAC_Job_mmg_clnt << 16) | 0x0002)
#define MMGC_CANCEL_MODE_REPLY  ((TYP_FAC_Job_mmg_clnt << 16) | 0x0003)

//
// Class definition - mmgCKerBase
//

class mmgCKerBase_MessageMethods
{
public:
    // destructor

    virtual ~mmgCKerBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

//        virtual int  MmgRendererReady(const  void *) = 0;

    //
    // Mode interface.
    //
    virtual int InstallMode(const  void*) = 0;

    virtual int CancelMode(const  void*) = 0;

    virtual int ModeStateChange(const   void*) = 0;

    virtual int StepStateChange(const   void*) = 0;

    //        virtual int DirectManipulation( const  void* ) = 0;

    virtual int OptionCB(const   void*) = 0;

    virtual int CheckBailout(const   void*) = 0;

    virtual int BgColor(const   void*) = 0;

    virtual int ExecutePickStep(const  void*) = 0;

    virtual int ExecuteLoopPickStep(const  void*) = 0;

    virtual int ExecuteOrderedPickStep(const  void*) = 0;

    virtual int ReexecutePickStep(const  void*) = 0;

    virtual int ClearPickStack(const  void*) = 0;

    virtual int EndPicking(const  void*) = 0;

    virtual int SuspendPickStep(const  void*) = 0;

    virtual int ResumePickStep(const  void*) = 0;

    virtual int CancelPickStep(const  void*) = 0;

    virtual int ExecuteSketchStep(const  void*) = 0;

    virtual int SuspendSketchStep(const  void*) = 0;

    virtual int ResumeSketchStep(const  void*) = 0;

    virtual int CancelSketchStep(const  void*) = 0;

    virtual int ClearSketchStack(const  void*) = 0;

    virtual int EndSketching(const  void*) = 0;

    virtual int DeactivateSketching(const  void*) = 0;
protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    mmgCKerBase_MessageMethods();

private:

    // copy and assignment not provided

    // explicitly not provided
    mmgCKerBase_MessageMethods(const mmgCKerBase_MessageMethods&);

    // explicitly not provided
    mmgCKerBase_MessageMethods& operator=(const mmgCKerBase_MessageMethods&);                            
};

class mmgCKerBase_ReturnMethods
{
public:

    // destructor

    virtual ~mmgCKerBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    mmgCKerBase_ReturnMethods();

    //
    //  Virtual method declarations for role methods 
    //  that issue/process replies .
    //

    virtual int BailoutReply(const  void*) = 0;

    virtual int ModeStateChangeReply(const  void*) = 0;
    virtual int CancelModeReply(const  void*) = 0;

private:

    // copy and assignment not provided

    // explicitly not provided
    mmgCKerBase_ReturnMethods(const mmgCKerBase_ReturnMethods&);

    // explicitly not provided
    mmgCKerBase_ReturnMethods& operator=(const mmgCKerBase_ReturnMethods&);
};
class mmgCKerBase
{
    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.
};

#endif /*mmgCKerBase_h*/
