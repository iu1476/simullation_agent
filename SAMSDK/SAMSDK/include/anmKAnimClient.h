/* -*- mode: c++ -*- */
#ifndef anmKAnimClient_h
#define anmKAnimClient_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <anmCEnums.h>
#include <cowListInt.h>
#include <cowListListInt.h>
#include <omuPrimType.h>

//
// SECTION: Forward Declarations
//
class  smgScene;

//
// SECTION: Class definition
//

class anmKAnimClient
{
public:
    anmKAnimClient();
    anmKAnimClient(omuObjectToDisplayTypeEnm type);
    virtual ~anmKAnimClient();

    // These methods must be implemented by the Module 

    virtual smgScene* GetScene(int);
    virtual void UpdateAnimatedScenes();

    // Return type indicates whether animation could be set.
    virtual bool SetAnimType(
        bool animAll, 
        cowListInt& vpIds,
        cowListListInt& layerIdx,
        anmCAnimType type
    );

    virtual bool SetAnimType(
        smgScene*,
        anmCAnimType type
    );

    virtual int  GetNumActiveFrames(int& startFrame, int& endFrame);
    virtual bool GetAnalysisPeriod(float& minTime, float& maxTime);

    virtual bool DisconnectAll();
    virtual bool DisconnectAnim(int vp);
    virtual bool ConnectAnim(int vp);
    omuObjectToDisplayTypeEnm ClientType() { return clientType; }
private:
    omuObjectToDisplayTypeEnm clientType; // 8, 2
};

#endif  // #ifdef anmKAnimClient_h