/* -*- mode: c++ -*- */
#ifndef gnwGraphicsNode_h
#define gnwGraphicsNode_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <gnwNode.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gnwGraphicsNode : public gnwNode
{
public:

    gnwGraphicsNode(gdrRenderer&);
    ~gnwGraphicsNode();

    // DNOTE: Color is specified on Color Pin 0, normals are on Normal Pin 0
    //        Neither color nor Normals are required. All geometry is 
    //        processed.
    //
    // DNOTE: WARNING: Solid primitives are processed as Points.



    void Enable(const gnwPinSet&);
    void Flush();
    void Sync();

    void Begin(gnwGRPrimitiveEnum);
    void Vertex(const g3dPoint&);
    void End();

    void SendColorAsID(bool bState) { bSendColorAsID = bState; }
    void Color(gnwPin, const g3dColor&);
    void Normal(gnwPin, const g3dVector&);

    void Bool(gnwPin, bool);                 // ignored
    void Ordinal(gnwPin, int);             // ignored
    void Cardinal(gnwPin, uint);           // ignored
    void Scalar(gnwPin, float);             // ignored
    void Vector(gnwPin, const g3dVector&);  // ignored
    void Tensor(gnwPin, const g3dTensor&);  // ignored

protected:

private:

    gdrRenderer& renderer; // 8, 1

    bool bSendColorAsID; // 16

    // Hide These
    gnwGraphicsNode(const gnwGraphicsNode&);
    gnwGraphicsNode& operator=(const gnwGraphicsNode&);
    int operator==(const gnwGraphicsNode&) const;
    int operator!=(const gnwGraphicsNode&) const;
};


#endif  // #ifdef gnwGraphicsNode_h