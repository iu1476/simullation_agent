/* -*- mode: c++ -*- */
#ifndef bmgEncodedSurface_h
#define bmgEncodedSurface_h

// Begin local includes

#include <bmeTypes.h>
#include <cowList.h>
#include <cowMap.h>
#include <QString>
#include <gdyTypes.h>

// bit offset for computation of persistent id
// first 4 bits (0-3) are for surface type 
// 5th bit (4) is for edge/face identifier
// next 27 bits(5-31) for the element index
//

#define bmg_SURF_TYPE_MASK 0xF
#define bmg_SURF_BOOL_MASK 0x1
#define bmg_SURF_ELEMENT_MASK 0x7FFFFFF

#define bmg_SURF_BOOL_OFFSET 4
#define bmg_SURF_ELEMENT_OFFSET 5

class bmgEncodedSurface
{
public:

    bmgEncodedSurface() { encodedId = 0; }
    bmgEncodedSurface(uint encoded_id);

    bmgEncodedSurface(gdySurfType sType, uint elemIndex, bool is_edge);

    ~bmgEncodedSurface() {};

    uint ElementIndex() const;
    uint FaceIndex() const;
    uint EdgeIndex() const;
    bmeCType CType() const;
    gdySurfType SurfType() const;

    uint Id() const { return encodedId; }
    bool IsEdge() const;

    uint PickId() const {
        return IsEdge() ? (ElementIndex() << 5) + (FaceIndex() << 2) + EdgeIndex() :
            (ElementIndex() << 3) + FaceIndex();
    }

private:
    uint encodedId;
};

COWLIST_DECL(bmgEncodedSurface, bmgArrayEncodedSurface);

COWMAP_ITER_DECL(QString, bmgArrayEncodedSurface, bmgMapString2ArraySurface);

#endif  // #ifndef bmgEncodedSurface_h