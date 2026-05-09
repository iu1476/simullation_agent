/* -*- mode: c++ -*- */
#ifndef gnwGround_h
#define gnwGround_h

//
// Includes
//

// begin local includes

#include <gnwNode.h>
#include <qglobal.h>
//
// Forward declarations
//

//
// Class definition
//


class gnwGround : public gnwNode
{
public:

    gnwGround();
    ~gnwGround();

    void Enable(const gnwPinSet&);
    void Flush();
    void Sync();

    void Begin(gnwGRPrimitiveEnum);
    void Vertex(const g3dPoint&);
    void End();

    void Ordinal(gnwPin, int);
    void Cardinal(gnwPin, uint);
    void Bool(gnwPin, bool);
    void Color(gnwPin, const g3dColor&);
    void Normal(gnwPin, const g3dVector&);
    void Scalar(gnwPin, float);
    void Vector(gnwPin, const g3dVector&);
    void Tensor(gnwPin, const g3dTensor&);

    // The entire facility shares this static method. This eliminates
    // static objects in each .C file, which reaked havoc on SGI. The
    // method is implemented in gnwinitialize.C, so that it does NOT
    // reference a static object.

    static gnwGround* Ground();

private:

    // Hide these
    gnwGround(const gnwGround&);
    gnwGround& operator=(const gnwGround&);
    int operator==(const gnwGround&) const;
    int operator!=(const gnwGround&) const;
};

#endif  // #ifdef gnwGround_h