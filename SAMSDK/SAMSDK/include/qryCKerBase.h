/* -*- mode: c++ -*- */
#ifndef qryCKerBase_h
#define qryCKerBase_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


//
// Forward Declarations
//

class qryCKerBase;
class omuPrimitive;
class omuPrimPath;

//
// Includes
//
// Begin local includes
#include <ipcArchitecture.h>

//
// Class definition - qryCKerBase
//
#define QRYC_QRYREQUEST_MSG					((TYP_FAC_Job_qry_srvr  << 16 ) | 0x0001)
#define QRYC_REGISTER_PATH_MSG				((TYP_FAC_Job_qry_srvr  << 16 ) | 0x0002)
#define QRYC_UNREGISTER_PATH_MSG			((TYP_FAC_Job_qry_srvr  << 16 ) | 0x0003)
#define QRYC_REGISTER_INCLUSIVE_MSG			((TYP_FAC_Job_qry_srvr  << 16 ) | 0x0004)
#define QRYC_ASYNCH_REGISTER_MSG			((TYP_FAC_Job_qry_srvr  << 16 ) | 0x0005)
#define QRYC_UNREGISTER_INCLUSIVE_PATH_MSG	((TYP_FAC_Job_qry_srvr  << 16 ) | 0x0006)
#define QRYC_METHODVALUE_MSG				((TYP_FAC_Job_qry_srvr  << 16 ) | 0x0007)
#define QRYC_QRYREQUEST_REPLY_MSG			((TYP_FAC_Job_qry_clnt  << 16 ) | 0x0001)
#define QRYC_METHODVALUE_REPLY_MSG			((TYP_FAC_Job_qry_clnt  << 16 ) | 0x0002)

class qryCKerBase_MessageMethods
{
public:
    // destructor

    virtual ~qryCKerBase_MessageMethods();

    //  Virtual method declarations for role methods 
    //  that are the targets of send.

    virtual int QryRegisterPath(const void*) = 0;

    virtual int QryRegisterInclusive(const void*) = 0;

    virtual int QryAsynchRegister(const void*) = 0;

    virtual int QryUnRegisterPath(const void*) = 0;

    virtual int QryUnRegisterInclusivePath(const void*) = 0;

    virtual int QryRequest(const void*) = 0;

    virtual int MethodValue(const void*) = 0;

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    qryCKerBase_MessageMethods();

private:

    // copy and assignment not provided

    // explicitly not provided
    qryCKerBase_MessageMethods(const qryCKerBase_MessageMethods&);                            

    // explicitly not provided
    qryCKerBase_MessageMethods& operator=(const qryCKerBase_MessageMethods&);
};

class qryCKerBase_ReturnMethods
{
public:

    // destructor

    virtual ~qryCKerBase_ReturnMethods();

protected:

    //  constructor used by inherited classes-Consumer Client/Server Base

    qryCKerBase_ReturnMethods();

    //
    //  Virtual method declarations for role methods 
    //  that issue/process replies .
    //

    virtual int QryRequestReply(const void*) = 0;

    virtual int MethodValueReply(const void*) = 0;

private:

    // copy and assignment not provided

    // explicitly not provided
    qryCKerBase_ReturnMethods(const qryCKerBase_ReturnMethods&);

    // explicitly not provided
    qryCKerBase_ReturnMethods& operator=(const qryCKerBase_ReturnMethods&);
};

class qryCKerBase
{

    //  Really above classes should be nested in here.  However due to
    //  virtual inheritance of nested classes this was not possible.

};

#endif /*qryCKerBase_h*/
