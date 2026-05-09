/* -*- mode: c++ -*- */

#ifndef smgLogo_h
#define smgLogo_h

//
// Begin local includes
//
#include <smgLogo.h>

//
// Forward declarations
//
class gdrRenderer;

///////////////////////////////////////////////////////////////////////////////
//
// Class definition
//

class smgLogo
{
public:
	smgLogo();
	~smgLogo();

	void Draw(gdrRenderer& renderer);
};

#endif // #ifdef smgLogo_h