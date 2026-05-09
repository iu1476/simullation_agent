/* -*- mode: c++ -*- */
#ifndef annKScene_h
#define annKScene_h

// Begin local includes

#include <gdyBaseScene.h>

//
// Forward declarations
//
class gdrRenderer;
class gdyEditor;

//
// Class definition
//
class annKScene : public gdyBaseScene
{
public:

    annKScene(int vp);
    ~annKScene();

    gdyEditor* Editor();

    virtual void SketchCB(gdrRenderer&);
    virtual void ASelectCB(gdrASelector&);
    virtual void DSelectCB(gdrASelector&);

private:
    gdyEditor* gdyeditor; // 1216, 152
};


#endif  // #ifdef annKScene_h
