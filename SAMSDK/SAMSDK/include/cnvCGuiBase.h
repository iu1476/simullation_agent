/* -*- mode: c++ -*- */
#ifndef  cnvCGuiBase_h
#define  cnvCGuiBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class cnvCGuiBase;
class cnvCCreateViewData;
class cnvCPostingData;
class cnvCLeadData;
class cnvCTextData;
class omuPrimTuple;
class omuPrimNumber;

//
// Includes
//
// Begin local includes
#include <ipcArchitecture.h>

//
// Define Message Component IDs.
//
#define CNVC_CHANGE_DEF_ATTR_MSG      ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0001)
#define CNVC_CREATE_VIEW_MSG          ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0002)
#define CNVC_MOVE_POST_MSG            ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0003)
#define CNVC_RESIZE_POST_MSG          ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0004)
#define CNVC_RECONFIG_POST_MSG        ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0005)
#define CNVC_DELETE_POST_MSG          ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0006)
#define CNVC_RAISE_POST_MSG           ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0007)
#define CNVC_LOWER_POST_MSG           ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0008)
#define CNVC_CURRENT_VIEW_MSG         ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0009)
#define CNVC_CREATE_TEXT_MSG          ((TYP_FAC_Mot_cnv_srvr << 16) | 0x000a)
#define CNVC_CREATE_ARROW_MSG         ((TYP_FAC_Mot_cnv_srvr << 16) | 0x000b)
#define CNVC_POST_ATTR_CHANGE_MSG     ((TYP_FAC_Mot_cnv_srvr << 16) | 0x000c)
#define CNVC_MAXIMIZE_VIEW_MSG        ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0010)
#define CNVC_MINIMIZE_VIEW_MSG        ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0011)
#define CNVC_RESTORE_VIEW_MSG         ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0012)
#define CNVC_ICON_ORIGIN_MSG          ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0013)
#define CNVC_RESTORED_CONFIG_MSG      ((TYP_FAC_Mot_cnv_srvr << 16) | 0x0014)
//
// Class definition - cnvCGuiBase
//

class cnvCGuiBase_MessageMethods
{
public:
    // destructor

    virtual ~cnvCGuiBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

    virtual int CreateView(const void*) = 0;
    virtual int MovePost(const void*) = 0;
    virtual int ResizePost(const void*) = 0;
    virtual int ReconfigPost(const void*) = 0;
    virtual int DeletePost(const void*) = 0;
    virtual int RaisePost(const void*) = 0;
    virtual int LowerPost(const void*) = 0;
    virtual int CurrentView(const void*) = 0;
    virtual int PostAttrChange(const void*) = 0;
    virtual int MaximizeViewport(const void*) = 0;
    virtual int MinimizeViewport(const void*) = 0;
    virtual int RestoreViewport(const void*) = 0;
    virtual int SetIconOrigin(const void*) = 0;
    virtual int SetRestoredConfig(const void*) = 0;
    virtual int ChangeDefAttr(const void*) = 0;
    virtual int CreateText(const void*) = 0;
    virtual int CreateArrow(const void*) = 0;
protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cnvCGuiBase_MessageMethods();

private:

    // copy and assignment not provided

    cnvCGuiBase_MessageMethods(
        const cnvCGuiBase_MessageMethods&
    );                            // explicitly not provided

    cnvCGuiBase_MessageMethods&
        operator = (
            const cnvCGuiBase_MessageMethods&
            );                            // explicitly not provided
};

class cnvCGuiBase_ReturnMethods
{
public:

    // destructor

    virtual
        ~cnvCGuiBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    cnvCGuiBase_ReturnMethods();

private:

    // copy and assignment not provided

    cnvCGuiBase_ReturnMethods(
        const cnvCGuiBase_ReturnMethods&
    );                                         // explicitly not provided

    cnvCGuiBase_ReturnMethods&
        operator = (
            const cnvCGuiBase_ReturnMethods&
            );                                         // explicitly not provided

};
class cnvCGuiBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*cnvCGuiBase_h*/
