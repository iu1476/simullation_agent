/* -*- mode: c++ -*- */
#ifndef gtkCVM2Enums_h
#define gtkCVM2Enums_h

enum VMModeEnum 
{
    VMMagnifyZoom = 0,
    VMTwoPtZoom,
    VMRotate,
    VMPan,
    VMFit,
    VMCycle,
    VMCannedFront,  //KDBGL Canned shoud follow g3d_Camera's Canned enums
    VMCannedBack,
    VMCannedTop,
    VMCannedBottom,
    VMCannedLeft,
    VMCannedRight,
	VMCannedLeft2,
	VMCannedRight2,
	VMCannedTop2,
    VMCannedIso,
	VMCannedIso2,
    VMCannedV1,
    VMCannedV2,
    VMCannedV3,
    VMCannedV4,
    VMSave,
    VMCompass,
    VMMaxManip
};

#endif  // #ifdef gtkCVM2Enums_h

