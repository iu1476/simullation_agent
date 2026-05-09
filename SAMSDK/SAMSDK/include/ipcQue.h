#ifndef  ipcQue_h
#define  ipcQue_h

class bioIdevice;
class ipcScopedMsg;

// Begin local includes 
#include <ipcSocket.h>
#include <ipcIsokStreamDevice.h>
#include <ipcOsokStreamDevice.h>
#include <ipcIdent.h>
#include <ipcVehicleType.h>
#include <typTypeTag.h>

#include <bioPtrQueue.h>
#include <bioIinternalFilter.h>
#include <bioOinternalFilter.h>


struct ipcMsgInfo
{
    bioIdevice* ipc;   // input bio_buffer provider
    ipcIdent         mt;    // actor/role/method message id
    ipcVehicleType   vt;    //msg vehicle type - need to know if reply
    ipcScopedMsg* messageBody;
};

BIOPTRQUEUE_DECL(ipcMsgInfo, MsgInfoPtrQ);

//BIOPTRQUEUE_DECL(ipcMsgInfo, MsgInfoPtrQ);

class ipcQue
{
    //both are not implemented
    ipcQue& operator= (const ipcQue&);
    ipcQue(const ipcQue&);

    //  queue entry structure.  Queue is a linked list of entries with an
    //  enq to the rear and a deq from the front.
    ipcIdent Id; // 8, 2
    MsgInfoPtrQ msgQ; // 16, 2; 24, 3; 32, 4
    ipcIsokStreamDevice idev; // 40, 5
    ipcOsokStreamDevice odev; // 72, 9
public:

    //  constructor/destructor
    ipcQue(const ipcIdent id, const ipcSocket& sock);

    virtual ~ipcQue();

    void deq(ipcIdent& m,         // actor/role/method message id 
        ipcVehicleType& vehicletype,
        ipcScopedMsg** messageBody);

    void RemoteSend(const ipcIdent,    // actor/role/method message id
        const void*,               // msg component pointer
        typTypeTag,               // msg type tag
        const ipcVehicleType);     // calling routine Send Type 

};
#endif /*ipc_Que_h*/
