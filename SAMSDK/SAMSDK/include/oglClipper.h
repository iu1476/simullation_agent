/* -*- mode: c++ -*- */
#ifndef oglClipper_h
#define oglClipper_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <g3dPoint.h>
#include <g3dColor.h>

//
// Forward declarations
//

//
// Class definition
//

class oglClipper
{
public:

    oglClipper() : boundary(Top), s(), sc(), nv(0) {}
    ~oglClipper() {}

    enum StatusEnum
    {
        Inside = 0,
        Crossing,
        Outside
    };

    StatusEnum ClipPoint(g3dPoint&);
    StatusEnum ClipLine(g3dPoint*);
    StatusEnum ClipLine(g3dPoint*, g3dColor*);
    // DNOTE: The next two assume that the arrays given have enough 
    //        storage for the number of verts that may be generated.
    //        It is safest to use a sizeable buffer [32]
    StatusEnum ClipPolygon(g3dPoint*, int& nv);
    StatusEnum ClipPolygon(g3dPoint*, g3dColor*, int& nv);

private:

    enum BoundaryEnum
    {
        Top = 0,
        Bottom,
        Right,
        Left,
        Back,
        Front
    };

    enum { Max = 64 };

    uint OutCode(const g3dPoint&) const;
    // DNOTE: these next two do not return bool for specific reasons.
    int InsideBoundary(const g3dPoint&) const;
    int InsideAll(const g3dPoint&) const;
    float Intersect(const g3dPoint& s, const g3dPoint& p) const;
    void NextBoundary() { boundary = (BoundaryEnum)((int)boundary + 1); }

    BoundaryEnum boundary; // 0, 0
    g3dPoint   s; // 4, 1; 8, 2; 12, 3; 16, 4
    g3dColor   sc; // 20, 5; 24, 6; 28, 7; 32, 8
    g3dPoint   pbuf[Max]; // 36, 
    g3dColor   cbuf[Max]; // 1060
    int       nv; // 2084, 521
};

//
// Required inlines
//


inline uint
oglClipper::OutCode(const g3dPoint& p) const
{
    uint code = 0x0;
    if (p.GetY() >= p.GetW()) code |= 0x1;  // above Top
    else if (p.GetY() <= -p.GetW()) code |= 0x2;  // below bottom
    if (p.GetX() >= p.GetW()) code |= 0x4;  // right of Right
    else if (p.GetX() <= -p.GetW()) code |= 0x8;  // left of Left
    if (p.GetZ() >= p.GetW()) code |= 0x10; // father than Back
    else if (p.GetZ() <= -p.GetW()) code |= 0x20; // closer than Front
    return code;
}

inline int oglClipper::InsideAll(const g3dPoint& p) const
{
    return ((p.GetY() < p.GetW()) &&
        (p.GetY() > -p.GetW()) &&
        (p.GetX() < p.GetW()) &&
        (p.GetX() > -p.GetW()) &&
        (p.GetZ() < p.GetW()) &&
        (p.GetZ() > -p.GetW()));
}

inline oglClipper::StatusEnum oglClipper::ClipPoint(g3dPoint& v)
{
    return (InsideAll(v)) ? Inside : Outside;
}

#endif  // #ifdef oglClipper_h