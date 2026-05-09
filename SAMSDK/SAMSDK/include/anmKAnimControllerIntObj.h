/* -*- mode: c++ -*- */
#ifndef anmKAnimControllerIntObj_h
#define anmKAnimControllerIntObj_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <omuInterfaceObj.h>

//
// SECTION: Forward Declarations
//
class smgScene;
class anmCAnimControllerCTX;

//
// SECTION: Class definition for anmKAnimControllerIntObj
//

class anmKAnimControllerIntObj : public omuInterfaceObj
{
public:
    anmKAnimControllerIntObj(const omuShortcut&);
    anmKAnimControllerIntObj(const anmKAnimControllerIntObj& copy);
    ~anmKAnimControllerIntObj();

    /////////////////////
    // Player controls
    omuPrimitive* play(omuArguments& args);
    omuPrimitive* stop(omuArguments& args);
    omuPrimitive* incrementFrame(omuArguments& args);
    omuPrimitive* decrementFrame(omuArguments& args);
    omuPrimitive* showFirstFrame(omuArguments& args);
    omuPrimitive* showLastFrame(omuArguments& args);
    omuPrimitive* showFrame(omuArguments& args);
    omuPrimitive* setValues(omuArguments& args);

    /////////////////////
    // Get methods for current state
    omuPrimitive* GetAnimType();
    omuPrimitive* GetAnimState();
    omuPrimitive* GetAnimationOptions();
    omuPrimitive* GetViewports();
    omuPrimitive* GetStatus();
    omuPrimitive* GetNumActiveFrames();
    omuPrimitive* GetStartFrame();

    // used for dynamic typing.
    static const char* TypeName();

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

private:
    void  SetAnimControllerCTX(const anmCAnimControllerCTX& context);
    const anmCAnimControllerCTX& ConstGetAnimControllerCTX() const;

};

#endif  // #ifdef anmKAnimControllerIntObj_h
