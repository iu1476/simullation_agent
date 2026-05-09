/* -*- mode: c++ -*- */
#ifndef dsrKSessionFragment_h
#define dsrKSessionFragment_h

//
// Includes
//

// Begin local includes
#include <sesKSessionFragment.h>

//
// Class definition
//
class dsrKSessionFragment : public sesKSessionFragment
{
public:
	dsrKSessionFragment();
	~dsrKSessionFragment();
	omuPrimitive* Copy() const;
	omuPrimitive* GetDetailPlotRepos();

private:
};

#endif  // #ifdef dsrKSessionFragment