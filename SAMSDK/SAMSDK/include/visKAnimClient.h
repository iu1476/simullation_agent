/* -*- mode: c++ -*- */
#ifndef visKAnimClient_h
#define visKAnimClient_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <anmKAnimClient.h>

//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition
//

class visKAnimClient : public anmKAnimClient
{
public:
    visKAnimClient();
    ~visKAnimClient();

    // Methods for the Toolset
    virtual smgScene* GetScene(int);
    virtual void UpdateAnimatedScenes();

    virtual bool SetAnimType(smgScene*, anmCAnimType type);
    virtual bool SetAnimType(
        bool animAll, 
        cowListInt& vpIds,
        cowListListInt& layerIdx,
        anmCAnimType type
    );

    virtual int  GetNumActiveFrames(int& startFrame, int& endFrame);
    virtual bool GetAnalysisPeriod(float& minTime, float& maxTime);

    virtual bool DisconnectAll();
    virtual bool DisconnectAnim(int vp);
    virtual bool ConnectAnim(int vp);
private:

};

#endif  // #ifdef visKAnimClient_h