/* -*- mode: c++ -*- */

#ifndef rgnKRegionIntObj_h
#define rgnKRegionIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <omuVarrayPtr.h>
#include <cowMapInt2ArrayString.h>
#include <ftrPrimaryObjShortcut.h>

//
// Forward declarations
//


//
// Class definition
//
class rgnKBag;
class brpGeomSeqIntObj;
class omuArguments;
class ftrPrimaryObject;
class mesSeqIntObj;
class gdyCompositeHitSet;

class rgnKRegionIntObj : public omuInterfaceObj
{
public:

    // Constructors, Destructor
    rgnKRegionIntObj(omuArguments& args);
    rgnKRegionIntObj(const rgnKRegionIntObj& copy);
    rgnKRegionIntObj(const ftrPrimaryObjShortcut& po,
        const gdyCompositeHitSet& hitset);
    ~rgnKRegionIntObj();

    static const char* TypeName();    // used for dynamic typing.

    omuPrimitive* GetVertices(void);
    omuPrimitive* GetEdges(void);
    omuPrimitive* GetFaces(void);
    omuPrimitive* GetCells(void);
    omuPrimitive* GetReferencePoints(void);

    omuPrimitive* GetXVertices(void);
    omuPrimitive* GetXEdges(void);
    omuPrimitive* GetXFaces(void);

    omuPrimitive* GetElements(void);
    omuPrimitive* GetNodes(void);
    omuPrimitive* GetElemFaces(void);
    omuPrimitive* GetElemEdges(void);

    omuPrimitive* GetSide1Faces(void);
    omuPrimitive* GetSide2Faces(void);
    omuPrimitive* GetSide12Faces(void);
    omuPrimitive* GetSide1Edges(void);
    omuPrimitive* GetSide2Edges(void);
    omuPrimitive* GetSide12Edges(void);
    omuPrimitive* GetEnd1Edges(void);
    omuPrimitive* GetEnd2Edges(void);
    omuPrimitive* GetCircumEdges(void);
    omuPrimitive* GetSide1Elements(void);
    omuPrimitive* GetSide2Elements(void);
    omuPrimitive* GetSide12Elements(void);
    omuPrimitive* GetFace1Elements(void);
    omuPrimitive* GetFace2Elements(void);
    omuPrimitive* GetFace3Elements(void);
    omuPrimitive* GetFace4Elements(void);
    omuPrimitive* GetFace5Elements(void);
    omuPrimitive* GetFace6Elements(void);
    omuPrimitive* GetEnd1Elements(void);
    omuPrimitive* GetEnd2Elements(void);
    omuPrimitive* GetCircumElements(void);
    omuPrimitive* GetReinforcement(void);

    void SetReinforcement(bool val) { reinforcement = val; }

    virtual omuPrimitive* Copy() const;

    // create a new CAE Set from the contents of this region
    uint CreateSetRegion(ftrPrimaryObject& po,
        const QString& setName,
        bool isInternal);

    // create a new CAE Surface from the contents of this region
    uint CreateSurfaceRegion(ftrPrimaryObject& po,
        const QString& surfName,
        bool isInternal);

    virtual QString FullRepr() const;

    void GetCompositeHits(gdyCompositeHitSet& hitset);

private:
    void BuildRepr();


    // set-based references to entities
    const brpGeomSeqIntObj* vertices; // 584, 73
    const brpGeomSeqIntObj* edges; // 592, 74
    const brpGeomSeqIntObj* faces; // 600, 75
    const brpGeomSeqIntObj* cells; // 608, 76
    const brpGeomSeqIntObj* xVertices; // 616, 77
    const brpGeomSeqIntObj* xEdges; // 624, 78
    const brpGeomSeqIntObj* xFaces; // 632, 79
    omuVarrayPtr refPtArray; // 640
    omuVarrayPtr skinFaceArray; // 672
    omuVarrayPtr skinEdgeArray; // 704
    omuVarrayPtr stringerArray; // 736
    const mesSeqIntObj* elements; // 768, 96
    const mesSeqIntObj* nodes; // 776, 97
    const mesSeqIntObj* elemFaces; // 784, 98
    const mesSeqIntObj* elemEdges; // 792, 99

    cowMapInt2ArrayString reinfNames; // 800

    // surface-based references to entities
    const brpGeomSeqIntObj* side1Faces; // 824, 103
    const brpGeomSeqIntObj* side2Faces; // 832, 104
    const brpGeomSeqIntObj* side12Faces; // 840, 105
    const brpGeomSeqIntObj* side1Edges; // 848, 106
    const brpGeomSeqIntObj* side2Edges; // 856, 107
    const brpGeomSeqIntObj* side12Edges; // 864, 108
    const brpGeomSeqIntObj* end1Edges; // 872, 109
    const brpGeomSeqIntObj* end2Edges; // 880, 110
    const brpGeomSeqIntObj* circumEdges; // 888, 111
    const mesSeqIntObj* side1Elements; // 896, 112
    const mesSeqIntObj* side2Elements; // 904, 113
    const mesSeqIntObj* side12Elements; // 912, 114
    const mesSeqIntObj* face1Elements; // 920, 115
    const mesSeqIntObj* face2Elements; // 928, 116
    const mesSeqIntObj* face3Elements; // 936, 117
    const mesSeqIntObj* face4Elements; // 944, 118
    const mesSeqIntObj* face5Elements; // 952, 119
    const mesSeqIntObj* face6Elements; // 960, 120
    const mesSeqIntObj* end1Elements; // 968, 121
    const mesSeqIntObj* end2Elements; // 976, 122
    const mesSeqIntObj* circumElements; // 984, 123

    bool reinforcement; // 992
    bool skin; // 993
    bool stringer; // 994

    bool _ownsObjects;  // 995, Is memory for objects owned?

    QString repr; // 1000, 125; 1008, 126
    QString skinFaceRepr, skinEdgeRepr, stringerRepr; // 1016, 127; 1024, 128; 1032, 129; 1040, 130; 1048, 131; 1056, 132
};

#endif  // #ifdef rgnKRegionIntObj_h