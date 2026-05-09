/* -*- mode: c++ -*- */
#ifndef g3dColorArray_h
#define g3dColorArray_h

//
// Begin local includes
#include <qglobal.h>
#include <g3dColor.h>
//
//
// SECTION: Forward declarations
//
struct g3dNodeAttr
{
    uchar  nodeColor;
    uchar  nodeSymbolType;    //cast to g3d_MarkerEnum
    uchar  nodeSymbolSize;    //cast to g3d_MarkerSizeEnum
};

enum g3dElemAttrIndex
{
    g3d_WfHdColorIndex = 0,
    g3d_FlSdColorIndex = 1,
    g3d_FillColorIndex = 2,
    g3d_ColorIndexMask = g3d_WfHdColorIndex | g3d_FlSdColorIndex | g3d_FillColorIndex,
    g3d_FaceIndex = 4,
    g3d_FaceWfHdIndex = g3d_FaceIndex | g3d_WfHdColorIndex,
    g3d_FaceFlSdIndex = g3d_FaceIndex | g3d_FlSdColorIndex,
    g3d_FaceFillIndex = g3d_FaceIndex | g3d_FillColorIndex
};

struct g3dElemAttr
{
    uchar color[3];
};

enum g3dColorId
{
    g3d_As_Is_Color = 0xfe,
    g3d_Default_Color = 0xff
};

union g3dIntColor
{
    unsigned char bColor[4];
    unsigned int  iColor;
};

//
// SECTION: Class definition
//
class g3dColorArray
{
public:
    g3dColorArray() : colorArray(0), colorArrayLength(0) {};
    virtual ~g3dColorArray();

    g3dColorArray(const g3dColorArray&);
    g3dColorArray& operator=(const g3dColorArray&);

    unsigned int NumColors() const
    {
        return colorArrayLength;
    }

    void Cleanup();
    g3dColor GetColor(unsigned int colorId) const;
    g3dColor IntToFloatColor(unsigned int color) const;
    void GetColor(unsigned int colorId, float& r, float& g, float& b) const;
    unsigned int CheckColor(const g3dColor& col);
    unsigned int Color(unsigned int index) const
    {
        return (index < colorArrayLength ? colorArray[index].iColor : 0xFFFFFFFF);
    }

    unsigned int operator[](unsigned int index) const
    {
        return colorArray[index].iColor;
    }
    void SetAlpha(float  alpha);

    // Modify colors if necessary to contrast with the given color
    void ContrastColors(const g3dColor& baseColor);

protected:
    g3dIntColor* colorArray; // 8, 1
    unsigned int colorArrayLength; // 16, 4

};
#endif  // #ifndef G3D_COLOR_H