/* -*- mode: c++ -*- */
#ifndef anmKAnimToolset_h
#define anmKAnimToolset_h

//
// SECTION: System includes
//
#include <sys/types.h>

//
// Begin Local Includes
//
#include <anmKPytModule.h>
#include <omiSingleton.h>
#include <anmKAnimClient.h>

#include <anmCAnimControllerCTX.h>
#include <anmCAnimationOptionsCTX.h>

#include <cowListInt.h>
//
// SECTION: Forward Declarations
//
class modCMode;
class pyoModule;
class anmKViewFragment;
class anmKSessionFragment;
class utiSpawnSource;
class smgScene;
class anmKAnimator;
class anmKAnimClient;

typedef anmKAnimClient* anmKAnimClientPtr;
COWLIST_ITER_DECL(anmKAnimClientPtr, anmKAnimClientList);
//
// SECTION: Class definition
//

class anmKAnimToolset : public omiSingleton<anmKAnimToolset>
{
	friend class omiSingleton<anmKAnimToolset>;
	anmKAnimToolset();

public:
	~anmKAnimToolset();

	//
	// Get Python module of the toolset
	//
	pyoModule* PytModule() { return m_pytModule; }

	// Set Client
	void AddClient(anmKAnimClient* c);
	anmKAnimClient* GetClient(omuObjectToDisplayTypeEnm type);
	bool RemoveClient(anmKAnimClient* c);

	smgScene* GetScene(int vpId);
	void UpdateAnimatedScenes();
	bool SetAnimType(smgScene*, anmCAnimType type);

	bool SetAnimType(bool animAll, cowListInt& vpIds,
		cowListListInt& layerIdx, anmCAnimType type);

	void InstallAnimTimer();
	float GetAnimSpeed();
	bool IsAnimLoop() const { return m_animLoopFlag; }
	void Play(int timeToPlay);
	void PauseAnimation(bool flag);
	void Stop();
	bool FrameInc();
	bool FrameInc(int fIdx);
	bool FrameDec();
	bool FrameDec(int fIdx);
	bool FrameNext();
	bool Frame(int frame, float frameValue);
	bool Home();
	bool End();

	void UpdateModelPeriod();
	bool IsAnimOn(int vp) const;
	bool GetMoviePeriod(int vp, float& startTime, float& endTime) const;
	int GetMovieNumFrames(int vp, int& startFrame, int& endFrame) const;

	//////////////////////////////////////////
	// set the animation controller, animation options
	void SetAnimControllerCTX(int vp, const anmCAnimControllerCTX& ctx);
	void SetAnimationOptionsCTX(const anmCAnimationOptionsCTX& ctx);

	//////////////////////////////////////////
	// get the animation controller, animation options
	const anmCAnimControllerCTX& ConstGetAnimControllerCTX() const
	{
		return m_animController;
	}

	const anmCAnimationOptionsCTX& ConstGetAnimationOptionsCTX() const;
	anmCAnimationOptionsCTX& GetAnimationOptionsCTX()
	{
		return m_animationOptions;
	}
	bool CheckMovieUse(const QString& name, bool isUsed, bool doUpdate);
	bool CheckMovieUse(int vpId);

private:
	// This client is a pointer to a "real" client (i.e. module) or
	// null if there are no clients.
	anmKAnimClientList m_clients; // 0

	anmKPytModule* m_pytModule; // 32, 4 python module
	anmKViewFragment* m_viewFragment; // 40, 5
	anmKSessionFragment* m_sessionFragment; // 48, 6

	anmKAnimator* m_animator; // 56, 7

	bool m_animPauseFlag; // 64
	bool m_animLoopFlag; // 65

	anmCAnimControllerCTX m_animController; // 68 1per session
	anmCAnimationOptionsCTX m_animationOptions; // 120 1per session

	static void AnimCB();

};

#endif // #ifdef anmKAnimToolset_h