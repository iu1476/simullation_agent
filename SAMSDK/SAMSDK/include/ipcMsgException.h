/*   -*- mode: c++ -*-   */
#ifndef ipcMsgException_h
#define ipcMsgException_h

// Begin local includes
#include <nexPrimException.h>

enum ipcIPCMsgErrorTypeEnm 
{
    ipc_NO_ERROR,
    ipc_TOO_MUCH_SENT,
    ipc_TOO_LITTLE_SENT,
    ipc_CONNECTION_BROKEN
};

NEXPRIMEXCEPTION_DECL(ipcIPCMsgErrorTypeEnm, ipcMsgException, 1);

#endif /* ipcMsgException_h */