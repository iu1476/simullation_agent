/* -*- mode: c++ -*- */
#ifndef smgAttributeColor_h
#define smgAttributeColor_h

// Begin local includes
#include <cowListString.h>
#include <g3dColorArray.h>
#include <omuAtom.h>
#include <omuVarrayPtr.h>
//
// Class definition
//

class smgAttributeColor
{

public:

    // Constructor, Destructor
    smgAttributeColor();
    virtual ~smgAttributeColor();

    virtual const omuAtom& Type() const = 0;
    virtual void GetNames(void* scene, cowListString&) = 0;
    virtual void InitData(void* scene);
    virtual void ProcessName(
        void* scene,
        int colorId,
        const QString& name
    );

    // For Visualization
    virtual void ProcessName(
        void* scene, 
        int wireClr, 
        int edgeClr,
        int faceClr, 
        const QString& name,
        bool& usingDefaultElemColors,
        bool& usingDefaultNodeColors,
        g3dElemAttr***&, 
        g3dNodeAttr**&
    );
};

#endif  // #ifdef smgAttributeColor_h