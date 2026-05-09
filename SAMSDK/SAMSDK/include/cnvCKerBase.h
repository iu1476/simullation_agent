/* -*- mode: c++ -*- */
#ifndef  cnvCKerBase_h
#define  cnvCKerBase_h


#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class cnvCKerBase;
class omuPrimTuple;
class omuPrimNumber;

//
// Includes
//
// Begin local includes

#include <ipcArchitecture.h>

#define CNVC_CREATE_CONFIG_MSG       ((TYP_FAC_Job_cnv_srvr << 16) | 0x0001)
#define CNVC_DELETE_CONFIG_MSG       ((TYP_FAC_Job_cnv_srvr << 16) | 0x0002)
#define CNVC_EXPOSE_VIEWPORT_MSG     ((TYP_FAC_Job_cnv_srvr << 16) | 0x0003)
#define CNVC_MODIFY_CONFIG_MSG       ((TYP_FAC_Job_cnv_srvr << 16) | 0x0004)
#define CNVC_GET_COLOR_INFO_MSG      ((TYP_FAC_Job_cnv_srvr << 16) | 0x0007)
#define CNVC_CREATE_INITIAL_VIEW_MSG ((TYP_FAC_Job_cnv_srvr << 16) | 0x0008)
#define CNVC_EXPOSE_OVERLAY_MSG      ((TYP_FAC_Job_cnv_srvr << 16) | 0x0009)
#define CNVC_SET_VIEW_ID_MSG         ((TYP_FAC_Job_cnv_srvr << 16) | 0x000A)
#define CNVC_MAX_GEOMETRY_MSG        ((TYP_FAC_Job_cnv_srvr << 16) | 0x000B)
#define CNVC_MIN_GEOMETRY_MSG        ((TYP_FAC_Job_cnv_srvr << 16) | 0x000C)
#define CNVC_CLIPBOARD_COPY_MSG      ((TYP_FAC_Job_cnv_srvr << 16) | 0x000D)
#define CNVC_SPACEWARE_EVENT_MSG     ((TYP_FAC_Job_cnv_srvr << 16) | 0x000E)
#define CNVC_PRINT_SCREEN_MSG        ((TYP_FAC_Job_cnv_srvr << 16) | 0x000F)

// Replies


//
// Class definition - cnvCKerBase
//

class cnvCKerBase_MessageMethods
{
public:
    // destructor

    virtual ~cnvCKerBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

    virtual int CreateConfig(const void*) = 0;
    virtual int DeleteConfig(const void*) = 0;
    virtual int ExposeViewport(const void*) = 0;
    virtual int ExposeOverlay(const void*) = 0;
    virtual int ModifyConfig(const void*) = 0;
    virtual int SetViewId(const void*) = 0;
    virtual int MaximizeGeometry(const void*) = 0;
    virtual int MinimizeGeometry(const void*) = 0;
    virtual int CreateInitialView(const void*) = 0;
    virtual int ClipboardCopy(const void*) = 0;
    virtual int SpacewareEvent(const void*) = 0;
    virtual int PrintScreen() = 0;
    
protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cnvCKerBase_MessageMethods();

private:

    // copy and assignment not provided

    cnvCKerBase_MessageMethods(
        const cnvCKerBase_MessageMethods&
    );                            // explicitly not provided

    cnvCKerBase_MessageMethods&
        operator = (
            const cnvCKerBase_MessageMethods&
            );                            // explicitly not provided
};

class cnvCKerBase_ReturnMethods
{
public:

    // destructor

    virtual ~cnvCKerBase_ReturnMethods();


protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cnvCKerBase_ReturnMethods();

private:

    // copy and assignment not provided

    cnvCKerBase_ReturnMethods(
        const cnvCKerBase_ReturnMethods&
    );                                         // explicitly not provided

    cnvCKerBase_ReturnMethods&
        operator = (
            const cnvCKerBase_ReturnMethods&
            );                                         // explicitly not provided

};
class cnvCKerBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*cnvCKerBase_h*/
