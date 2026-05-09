/* -*- mode: c++ -*- */
#ifndef anmKSessionFragment_h
#define anmKSessionFragment_h

//
// Includes
//

//
// Begin local includes
//
#include <sesKSessionFragment.h>

//
// Class definition
//


class anmKSessionFragment : public sesKSessionFragment
{
public:
	anmKSessionFragment();
	~anmKSessionFragment();


	omuPrimitive* Copy() const;

	omuPrimitive* ImageAnimationCtor(omuArguments& args);
	omuPrimitive* AppendAnimationFrame(omuArguments& args);
	omuPrimitive* EndAnimation(omuArguments& args);

	omuPrimitive* SaveAnimations(omuArguments& args);
	omuPrimitive* MovieCtor(omuArguments& args);
	omuPrimitive* PlayAnimation(omuArguments& args);
	omuPrimitive* KillAnimation(omuArguments& args);
	omuPrimitive* TimeAnimation(omuArguments& args);

	omuPrimitive* SaveAnmOptions();
	omuPrimitive* AVIOptions();
	omuPrimitive* QuickTimeOptions();
	omuPrimitive* GetAnimController();
	omuPrimitive* GetMovies();
	omuPrimitive* DefaultAnimationOptions();

	omuPrimitive* GetImageAnimation();

private:

	omuPrimitive* InitAnimation(
		omuArguments& args,
		bool bOpenOnly
	);

	bool m_bWritingAnimation;

};

#endif // #ifdef anmKSessionFragment