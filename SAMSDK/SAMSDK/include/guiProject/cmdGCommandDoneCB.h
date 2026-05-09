/* -*- mode: c++ -*- */
#ifndef cmdGCommandDoneCB_h
#define cmdGCommandDoneCB_h

//
// forward declarations
//
class cmdGCommandDeliveryPrv;
class QString;

//
// Begin local includes
//
#include <ipcReply.h>

//
// class definition
//

class cmdGCommandDoneCB
{
    friend class cmdGKerClient;

    // Class Interface:   
public:
    cmdGCommandDoneCB(cmdGCommandDoneCB* deco = 0)
        : decorator(deco), reply(0) {}

    virtual ~cmdGCommandDoneCB();

    virtual void cmdContinue();

    void SendCommand(const QString&, bool writeToReplay = true, bool writeToJournal = false);

    // Is there a Reply?
    bool HasReply() const { return reply.HasValue(); };

    // this should be protected but needs to be called from Python/gxi/impl
    ipcReplyCOW GetReply();

    // Data Members:
protected:
    static int excThrown;
    cmdGCommandDoneCB* decorator; // 8, 1

private:
    ipcReplyCOW reply; // 16, Set only by cmdGKerClient
};
#endif  // #ifdef cmdGCommandDoneCB_h