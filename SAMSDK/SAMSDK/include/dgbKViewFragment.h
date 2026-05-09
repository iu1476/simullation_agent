/* -*- mode: c++ -*- */
#ifndef dgbKViewFragment_h
#define dgbKViewFragment_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <sesKViewportFragment.h>

//
// SECTION: Forward declarations 
//
class smgScene;
class smgSceneColor;
class omuPrimitive;
//
// SECTION: Class definition
//

class dgbKViewFragment : public sesKViewportFragment
{
public:
    // DNOTE: It is possible to have an ODB display with no associated model.
    dgbKViewFragment();
    virtual ~dgbKViewFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;

    // Methods on object
    omuPrimitive* SetColor(omuArguments& args);
    omuPrimitive* DisableRefresh(omuArguments& args);
    omuPrimitive* EnableRefresh(omuArguments& args);
    omuPrimitive* EnableMultipleColors(omuArguments& args);
    omuPrimitive* DisableMultipleColors(omuArguments& args);
    omuPrimitive* DisableColorUpdates(omuArguments& args);
    omuPrimitive* EnableColorUpdates(omuArguments& args);
    omuPrimitive* GetColorMappings();
    omuPrimitive* GetColorMode();
    omuPrimitive* GetColorModes();
    omuPrimitive* GetUnassignedColor();
    omuPrimitive* GetTranslucency();
    omuPrimitive* HasGlobalTranslucency();

    // Display Group
    omuPrimitive* ShowDisplayGroup(omuArguments& args);


private:

    smgScene* GetScene() const;
};

#endif  // #ifdef dgbKViewFragment_h