/* -*- mode: c++ -*- */
#ifndef modCModePreReq_h
#define modCModePreReq_h


//
// Begin Local Includes
//
#include <omuPrimType.h>

class modCStrategy;
class modCMode;
//
// Class definition
//

class modCModePreReq
{
public:

    // Constructors, Destructor
    virtual ~modCModePreReq();

    modCModePreReq(modCMode* mode)
        :   type(omu_NONE), 
            needObj(false), 
            modePtr(mode), 
            installData(0) 
    {

    }

    modCModePreReq(modCMode* mode, omuPrimType t, bool need)
        :   type(t),
            needObj(need), 
            modePtr(mode), 
            installData(0) 
    {

    }

    virtual void CheckPreReq(const modCStrategy&, const omuPrimitive*);

    //  virtual needed to permit cows
    virtual modCModePreReq* Copy() const;
    // accessors
    omuPrimType GetType() const { return type; }
    modCMode& GetMode() const { return *modePtr; }
    const omuPrimitive* GetData() const { return installData; }
    bool NeedDisplayObj() const { return needObj; }

private:

    omuPrimType type; // 8, 1
    bool needObj; // 56, 56
    modCMode* modePtr; // 64, 8
    const omuPrimitive* installData; // 72, 9

};
#endif  // #ifdef modCModePreReq_h