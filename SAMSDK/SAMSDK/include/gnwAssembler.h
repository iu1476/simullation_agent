///////////////////////////////////////////////////////////////////////////////
#ifndef gnwAssembler_h
#define gnwAssembler_h

//
// Includes
//

// begin local includes

#include <gnwNode.h>
#include <gnwPinSet.h>
#include <gnwVBuffer.h>
#include <gnwPrimitive.h>

//
// Forward declarations
//


//
// Class definition
//


class gnwAssembler : public gnwNode
{
public:

    gnwAssembler();
    ~gnwAssembler();

    // Primitive definition
    void Begin(gnwGRPrimitiveEnum);
    void Vertex(const g3dPoint&);
    void End();

    // data
    void Ordinal(gnwPin p, int o);
    void Cardinal(gnwPin p, uint c);
    void Bool(gnwPin p, bool b);
    void Color(gnwPin p, const g3dColor& c);
    void Normal(gnwPin p, const g3dVector& n);
    void Scalar(gnwPin p, float s);
    void Vector(gnwPin p, const g3dVector& v);
    void Tensor(gnwPin p, const g3dTensor& t);


    // Some simple options
    void InterpolateNormals(bool b = false) { interpNorm = b; }
    void SetConstScalar(bool b) { isConstScalar = b; }

protected:

    //////////////////////////////
    // DNOTE: Derivatives need to tell gnwAssembler which data pins to
    //        load. Use 'SetInput' for this purpose.

    void SetInput(const gnwPinSet& ps) { psIn = ps; }


    ///////////////////////////////
    // Virtual process method

    virtual void Process(gnwGRPrimitiveEnum) = 0;

    ///////////////////////////////
    // Basic Busting utilities:
    //
    // These are only exposed to the derivates. If a derivative would like
    // to expose such functionality to the public, it should do so explicity.
    //
    // These methods will use the Primitive buffer to generate the extra
    // vertices. It will then save the current index map, and set the
    // Primitives index map so that the appropriate "sub-primitive" can
    // be indexed. The routine will then call the virtual Process method
    // above with the "sub-primitive" type as argument. This will be done for
    // all sub-primitives generated.


    ////////////////////////////////////////////////////////////////////
    // DNOTE: WARNING: These methods are not re-entrant!!!
    //                 (e.g. DO NOT bust Hex to quads, then turn around
    //                 and bust quads to tris.
    ////////////////////////////////////////////////////////////////////

    void LineToVerts();

    void Line2ToVerts();

    void TriToVerts();
    void TriToLines();

    void Tri2ToVerts();
    void Tri2ToLines2();

    void QuadToTris();
    void QuadToLines();
    void QuadToVerts();

    void Quad2ToVerts();
    void Quad2ToLines2();

    void Quad9ToVerts();
    void Quad9ToLines2();

    void TetraToTris();
    void TetraToLines();
    void TetraToVerts();

    void Tetra2ToVerts();
    void Tetra2ToLines2();

    void PrismToTetras();
    void PrismToArea();
    void PrismToTris();
    void PrismToLines();
    void PrismToVerts();

    void Prism2ToVerts();
    void Prism2ToLines2();

    void HexToTetras();
    void HexToQuads();
    void HexToTris();
    void HexToLines();
    void HexToVerts();

    void Hex2ToVerts();
    void Hex2ToLines2();

    //////////////////////
    // Basic subdivision methods
    void  SubdivideLine2(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);
    void  SubdivideLine3(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);
    void  SubdivideTri2(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);
    void  SubdivideQuad2(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);
    void  SubdivideQuad9(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);
    void  SubdivideTetra2(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);
    void  SubdividePrism2(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);
    void  SubdivideHex2(const int  refinementLevel,
        const int* nodeId,
        const int  newIdx);

    //////////////////////
    // The Primitive Buffer
    //
    // This buffer holds the constructed primitive (Input).
    // 
    // DNOTE: direct exposure of this member is used for efficiency.
    // DNOTE: Derivatives can write in this buffer, but they should be 
    //        very careful!

    gnwPrimitive     pbuf; // 8
    gnwPinSet        psIn; // 7568


    //////////////////////
    // Options
    bool InterpNorm() const { return interpNorm; }

private:

    ////////////////////
    // The "current' buffer. This buffer holds current values of the
    // stream.
    gnwVBuffer       cur; // 7788

    ////////////////////
    // Small state machine for primitive construction
    enum State
    {
        waiting = 0,
        busy
    };

    State             state; // 7904, 1976
    int             nv; // 7908, 1977
    gnwGRPrimitiveEnum prim; // 7912, 1978

    ////////////////////
    // options
    bool              interpNorm; // 7916
    bool              isConstScalar; // 7917

    void Load(gnwIdx, const g3dPoint&);


    ////////////////////
    // Idx map utils used by busting routines

    gnwIdx idx[gnwPrimitive::bufSz]; // 7920, 1980

    void SaveIdxMap();
    void RestoreIdxMap();

    ////////////////////
    // Interpolation utils
    void InterpQuadCenter(int, int, int, int, int centerIdx);
    void InterpTriCenter(int, int, int, int centerIdx);
    void Subdivide(
        const int numNode,
        const float* factor,
        const int* nodeId,
        const int newIdx
    );


    ////////////////////
    // Hidden
    gnwAssembler(const gnwAssembler&);
    gnwAssembler& operator=(const gnwAssembler&);
    int operator==(const gnwAssembler&) const;
    int operator!=(const gnwAssembler&) const;
};

//
// Inlines
//
inline void gnwAssembler::SaveIdxMap()
{
    // DNOTE: WARNING: Only copying first 8 elements (linear part of
    //                 gnwPrimitiveTypeEnum objects. Beware in case of
    //                 enhancements to gnw (i.e. addition of non-linear
    //                 elements.

    for (int i = 0; i < gnwPrimitive::bufSz; i++)
        idx[i] = pbuf.idx[i];
}

inline void gnwAssembler::RestoreIdxMap()
{
    // DNOTE: WARNING: Only copying first 8 elements (linear part of
    //                 gnwPrimitiveTypeEnum objects. Beware in case of
    //                 enhancements to gnw (i.e. addition of non-linear
    //                 elements.

    for (int i = 0; i < gnwPrimitive::bufSz; i++)
        pbuf.idx[i] = idx[i];
}


#endif  // #ifdef gnwAssembler_h