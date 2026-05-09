#ifndef cmdGCommandDeliveryPrv_h
#define cmdGCommandDeliveryPrv_h

#include <QString>
#include <cmdGGuiSrvrBase.h>
#include <cmdGCallBackPtrLst.h>

class cmdGCommandDoneCB;

class cmdGCommandDeliveryPrv : public cmdGGuiSrvrBase
{
	friend class cmdGCommandDeliveryRole;
    friend class cmdGCommandDeliveryQueue;
    friend class cmdGKerClient;
	cmdGCommandDeliveryPrv();

public:
	virtual ~cmdGCommandDeliveryPrv();

    virtual int Milestone(const void*);

    virtual int MilestoneMessageType(const void*);

    virtual int MilestoneCount(const void*);

    virtual int MilestonePercent(const void*);

    virtual int Landmark(const void*);

    virtual int HistoryLandmark(const void*);

    virtual int PrintSelected(const void*);

    virtual int Print(const void*);

    virtual int PrintToCli(const void*);

    virtual int PrintToMsgArea(const void*);

    virtual int LandmarkMessageType(const void*);

    virtual int Warning(const void*);

    virtual int WarningMessageType(const void*);

    virtual int FacilityMessage(const void*);

    virtual int Verbose(const void*);

    virtual int Display(const void*);

    virtual int Shutdown(const void*);

    virtual int Start(const void*);

    virtual int Finish(const void*);

    virtual int Lock(const void*);

    virtual int Unlock(const void*);

    virtual int ShowStop(const void*);

    virtual int CheckTimer(const void*);

    virtual int HideStop(const void*);

    virtual int GetInput(const void*);

    virtual int GetInputs(const void*);

    virtual int GetWarningReply(const void*);

    virtual int LicenseWarning(const void*);

    virtual int ReportDepracated(const void*);

private:
	cmdGCommandDeliveryPrv(const cmdGCommandDeliveryPrv&); // explicitly not provided
	cmdGCommandDeliveryPrv& operator = (const cmdGCommandDeliveryPrv&);

private:
    cmdGCommandDoneCB* callback; // 56, 7
    QString currentCmd; // 64
    QString nextCmd; // 80
    cmdGCommandDoneCB* postCallback; // 96, 12
    CbListType callbacks; // 104
};

extern cmdGCommandDeliveryPrv* cmdDeliveryPrv;
#endif