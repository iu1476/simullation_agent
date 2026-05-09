#ifndef  ipcVehicleType_h
#define  ipcVehicleType_h

#ifdef   InterfacePragma
#pragma  interface
#endif /*InterfacePragma*/


// Begin local includes 

#include <bioIfilter.h>
#include <bioOfilter.h>
//#include <omi_types.h>

typedef enum {
    NOVT,
    DIRECTIVE,
    EVENT,
    REQUEST,
    EVENT_ENV,
    DIRECTIVE_ENV,
    GENERAL_ENV,
    REPLY_REQ,
    REPLY_ENV,
    SAFE_EVENT
} ipcVehicleType;

#endif /*ipc_VehicleType_h*/
