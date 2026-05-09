/* -*- mode: c++ -*- */
#ifndef  qryCGuiBase_h
#define  qryCGuiBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class qryCGuiBase;
class omuQueryPathMsg;
//
// Includes
//
// Begin local includes

#include <ipcArchitecture.h>

//
// Class definition - qryCGuiBase
//

#define QRYC_PATH_EVENT_MSG				((TYP_FAC_Mot_qry_srvr  << 16 ) | 0x0001)
#define QRYC_REGISTER_EVENT_MSG			((TYP_FAC_Mot_qry_srvr  << 16 ) | 0x0002)
#define QRYC_EVAL_START_EVENT_MSG		((TYP_FAC_Mot_qry_srvr  << 16 ) | 0x0003)
#define QRYC_EVAL_END_EVENT_MSG			((TYP_FAC_Mot_qry_srvr  << 16 ) | 0x0004)
#define QRYC_INCLUSIVE_PATH_EVENT_MSG	((TYP_FAC_Mot_qry_srvr  << 16 ) | 0x0005)

class qryCGuiBase_MessageMethods
{
public:
    // destructor

    virtual ~qryCGuiBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

    virtual int QryPathEvent(const void*) = 0;

    virtual int QryInclusivePathEvent(const void*) = 0;

    virtual int QryRegisterEvent(const void*) = 0;

    virtual int QryEvalStartEvent(const void*) = 0;

    virtual int QryEvalEndEvent(const void*) = 0;

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    qryCGuiBase_MessageMethods();

private:

    // copy and assignment not provided

    qryCGuiBase_MessageMethods(const qryCGuiBase_MessageMethods&);
    // explicitly not provided

    qryCGuiBase_MessageMethods& operator=(const qryCGuiBase_MessageMethods&);
    // explicitly not provided
};

class qryCGuiBase_ReturnMethods
{
public:

    // destructor

    virtual ~qryCGuiBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    qryCGuiBase_ReturnMethods();

private:

    // copy and assignment not provided

    qryCGuiBase_ReturnMethods(const qryCGuiBase_ReturnMethods&);
    // explicitly not provided

    qryCGuiBase_ReturnMethods& operator=(const qryCGuiBase_ReturnMethods&);
    // explicitly not provided

};

class qryCGuiBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*qryCGuiBase_h*/
