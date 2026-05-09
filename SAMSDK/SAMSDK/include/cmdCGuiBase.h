/* -*- mode: c++ -*- */
#ifndef cmdCGuiBase_h
#define cmdCGuiBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class cmdCGuiBase;
class QString;
class omuPrimNumber;
class omuPrimTuple;
class cmdCMessageType;


//
// Includes
//
// Begin local includes
// 
//

//
// Define message ids.
//
// messages

#include <ipcArchitecture.h>
#define CMDC_MILESTONE_MSG   		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0001)
#define CMDC_LANDMARK_MSG    		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0002)
#define CMDC_WARNING_MSG     		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0003)
#define CMDC_VERBOSE_MSG     		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0004)
#define CMDC_DISPLAY_MSG     		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0005)
#define CMDC_SHUTDOWN_MSG    		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0006)
#define CMDC_START_MSG       		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0007)
#define CMDC_FINISH_MSG      		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0008)
#define CMDC_LOCK_MSG        		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0009)
#define CMDC_UNLOCK_MSG      		((TYP_FAC_Mot_cmd_srvr << 16) | 0x000A)
#define CMDC_SHOW_STOP_MSG   		((TYP_FAC_Mot_cmd_srvr << 16) | 0x000B)
#define CMDC_HIDE_STOP_MSG   		((TYP_FAC_Mot_cmd_srvr << 16) | 0x000C)
#define CMDC_MILESTONE_COUNT_MSG   	((TYP_FAC_Mot_cmd_srvr << 16) | 0x000D)
#define CMDC_MILESTONE_PERCENT_MSG	((TYP_FAC_Mot_cmd_srvr << 16) | 0x000E)
#define CMDC_WARNING_TYPE_MSG 		((TYP_FAC_Mot_cmd_srvr << 16) | 0x000F)
#define CMDC_MILESTONE_TYPE_MSG		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0010)
#define CMDC_LANDMARK_TYPE_MSG 		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0011)
#define CMDC_PRINT_MSG	 	        ((TYP_FAC_Mot_cmd_srvr << 16) | 0x0012)
#define CMDC_FACILITY_MSG	 		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0013)
#define CMDC_GET_INPUT_MSG    		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0014)
#define CMDC_GET_INPUTS_MSG    		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0015)
#define CMDC_PRINTTOCLI_MSG 		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0016)
#define CMDC_PRINTTOMSGAREA_MSG 	((TYP_FAC_Mot_cmd_srvr << 16) | 0x0017)
#define CMDC_GET_WARNING_REPLY_MSG	((TYP_FAC_Mot_cmd_srvr << 16) | 0x0018)
#define CMDC_CHECK_TIMER_MSG   		((TYP_FAC_Mot_cmd_srvr << 16) | 0x0019)
#define CMDC_LICENSE_WARNING_MSG	((TYP_FAC_Mot_cmd_srvr << 16) | 0x001A)
#define CMDC_REPORT_DEPRECATED_MSG	((TYP_FAC_Mot_cmd_srvr << 16) | 0x001B)
#define CMDC_HISTORYLANDMARK_MSG	((TYP_FAC_Mot_cmd_srvr << 16) | 0x001C)
#define CMDC_PRINTSELECTED_MSG	    ((TYP_FAC_Mot_cmd_srvr << 16) | 0x001D)

//
// Class definition - cmdCGuiBase
//

class cmdCGuiBase_MessageMethods
{
public:
    // destructor

    virtual ~cmdCGuiBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

    virtual int Milestone(const void*) = 0;

    virtual int MilestoneMessageType(const void*) = 0;

    virtual int MilestoneCount(const void*) = 0;

    virtual int MilestonePercent(const void*) = 0;

    virtual int Landmark(const void*) = 0;

    virtual int HistoryLandmark(const void*) = 0;

    virtual int PrintSelected(const void*) = 0;

    virtual int Print(const void*) = 0;

    virtual int PrintToCli(const void*) = 0;

    virtual int PrintToMsgArea(const void*) = 0;

    virtual int LandmarkMessageType(const void*) = 0;

    virtual int Warning(const void*) = 0;

    virtual int WarningMessageType(const void*) = 0;

    virtual int FacilityMessage(const void*) = 0;

    virtual int Verbose(const void*) = 0;

    virtual int Display(const void*) = 0;

    virtual int Shutdown(const void*) = 0;

    virtual int Start(const void*) = 0;

    virtual int Finish(const void*) = 0;

    virtual int Lock(const void*) = 0;

    virtual int Unlock(const void*) = 0;

    virtual int ShowStop(const void*) = 0;

    virtual int CheckTimer(const void*) = 0;

    virtual int HideStop(const void*) = 0;

    virtual int GetInput(const void*) = 0;

    virtual int GetInputs(const void*) = 0;

    virtual int GetWarningReply(const void*) = 0;

    virtual int LicenseWarning(const void*) = 0;

    virtual int ReportDepracated(const void*) = 0;

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cmdCGuiBase_MessageMethods();

private:

    // copy and assignment not provided

    cmdCGuiBase_MessageMethods(
        const cmdCGuiBase_MessageMethods&
    );                            // explicitly not provided

    cmdCGuiBase_MessageMethods&
        operator = (
            const cmdCGuiBase_MessageMethods&
            );                            // explicitly not provided
};

class cmdCGuiBase_ReturnMethods
{
public:

    // destructor

    virtual ~cmdCGuiBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cmdCGuiBase_ReturnMethods();

private:

    // copy and assignment not provided

    cmdCGuiBase_ReturnMethods(
        const cmdCGuiBase_ReturnMethods&
    );                                         // explicitly not provided

    cmdCGuiBase_ReturnMethods&
        operator = (
            const cmdCGuiBase_ReturnMethods&
            );                                         // explicitly not provided

};

class cmdCGuiBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*cmdCGuiBase_h*/
