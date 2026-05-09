/* -*- mode: c++ -*- */
#ifndef visKStateBlock_h
#define visKStateBlock_h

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

class visKStateBlock : public visKGraphicsBlock
{
public:
    visKStateBlock(visKSceneControl* control);
    ~visKStateBlock();

    void Draw(gdrRenderer& renderer);

private:

    int precision;
    void Init();

    // if false, calculates longest string 
    // else draws text

    void DrawText(gdrRenderer& renderer, bool actuallyDraw);

    //////////////////
    // Hidden
    visKStateBlock(const visKStateBlock&);
    visKStateBlock& operator=(const visKStateBlock&);
    int operator==(const visKStateBlock&) const;
    int operator!=(const visKStateBlock&) const;
};

#endif  // #ifdef visKStateBlock_h