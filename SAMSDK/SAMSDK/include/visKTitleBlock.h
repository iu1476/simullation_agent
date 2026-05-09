/* -*- mode: c++ -*- */

#ifndef visKTitleBlock_h
#define visKTitleBlock_h

//
// Begin local includes
//
#include <visKGraphicsBlock.h>

//
// Forward declarations
//
class visKSceneControl;
class gdrRenderer;

///////////////////////////////////////////////////////////////////////////////
//
// Class definition
//

class visKTitleBlock : public visKGraphicsBlock
{
public:
	visKTitleBlock(visKSceneControl* control);
	~visKTitleBlock();

	void Draw(gdrRenderer& renderer);

private:

	void Init();
	void DrawText(gdrRenderer& renderer, bool actuallyDraw);

	//////////////////
	// Hidden
	visKTitleBlock(const visKTitleBlock&);
	visKTitleBlock& operator=(const visKTitleBlock&);
	int operator==(const visKTitleBlock&) const;
	int operator!=(const visKTitleBlock&) const;
};

#endif // #ifdef visKTitleBlock_h