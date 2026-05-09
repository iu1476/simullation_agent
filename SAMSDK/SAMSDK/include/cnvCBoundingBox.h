#ifndef cnvCBoundingBox_h
#define cnvCBoundingBox_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//

//
// Constants
//

//
// Class definition
//

class cnvCBoundingBox
{
public:
    cnvCBoundingBox();
    cnvCBoundingBox(float x, float y, float width, float height);

    bool IsIntersecting(const cnvCBoundingBox&) const;
    bool DoesContain(const cnvCBoundingBox&) const;

    void Reset();
    void Resize(float width, float height);
    void Move(float X, float Y);
    void MoveRelative(float dX, float dY);
    void Set(float X, float Y, float width, float height);
    int SetRelative(float dX, float dY, float dwidth, float dheight);
    void Union(const cnvCBoundingBox&);
    void Union(float X, float Y, float width, float height);

    cnvCBoundingBox& operator=(const cnvCBoundingBox&);

    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;

private:
    float x;
    float y;
    float width;
    float height;
};



////////////////////////////////////////////////////////////
// cnvCBoundingBox

inline void cnvCBoundingBox::Reset()
{
    x = 0;
    y = 0;
    width = 0;
    height = 0;
}



inline void cnvCBoundingBox::Move(float X, float Y)
{
    x = X;
    y = Y;
}



inline void cnvCBoundingBox::MoveRelative(float dX, float dY)
{
    x += dX;
    y += dY;
}


inline void cnvCBoundingBox::Union(const cnvCBoundingBox& bb)
{
    Union(
        bb.x,
        bb.y,
        bb.width,
        bb.height
    );
}


inline float cnvCBoundingBox::GetX() const
{
    return x;
}


inline float cnvCBoundingBox::GetY() const
{
    return y;
}


inline float cnvCBoundingBox::GetWidth() const
{
    return width;
}


inline float cnvCBoundingBox::GetHeight()  const
{
    return height;
}


inline bool cnvCBoundingBox::DoesContain(const cnvCBoundingBox& bb) const
{
    return
        bb.x >= x &&
        bb.y >= y &&
        bb.x + bb.width <= x + width &&
        bb.y + bb.height <= y + height;
}


#endif  // #ifdef cnvCBoundingBox_h
