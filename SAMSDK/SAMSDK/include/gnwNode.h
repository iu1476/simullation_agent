/* -*- mode: c++ -*- */
#ifndef gnwNode_h
#define gnwNode_h

//
// Includes
//

// Begin local includes 

#include <qglobal.h>
#include <gnwTypes.h>

//
// Forward declarations
//

class gnwPinSet;
class gnwSocket;

class g3dPoint;
class g3dColor;
class g3dVector;
class g3dTensor;

//
// Class definition
//


class gnwNode
{
public:

    gnwNode();
    virtual ~gnwNode();

    virtual void Enable(const gnwPinSet&) = 0;
    virtual void Flush() = 0;
    virtual void Sync() = 0;
    virtual gnwSocket Compact();


    //////////////////////
    // Primitive Specification: Signals. 
    //
    // 'Begin', 'Vertex' and 'End' define geometry in a fashiion similar
    // to the OpenGL protocol, but encompass 3D elements as well.

    virtual void Begin(gnwGRPrimitiveEnum) = 0;
    virtual void Vertex(const g3dPoint&) = 0;
    virtual void End() = 0;

    //////////////////////
    // Primitive Specification: graphic and field data 
    //                          associated with each vertex
    // Each Data category may have more than one instance of the type
    // of data via the 'pin' number.
    //
    // Topology and Control:
    // 'Ordinal':   Specify connection numbers and other ids.
    // 'Cardinal':  Specify counts.
    // 'Bool':      Specify boolean flags.
    //
    // Basic graphics data:
    // 'Color':     Specify primitive color.
    // 'Normal':    Specify the geometric normal of a primitive.
    //
    // Field Data:
    // 'Scalar':    Specify a scalar field value.
    // 'Vector':    Specify a vector field value.
    // 'Tensor':    Specify a Tensor field value.
    //

    virtual void Ordinal(gnwPin, int) = 0;
    virtual void Cardinal(gnwPin, unsigned int) = 0;
    virtual void Bool(gnwPin, bool) = 0;
    virtual void Color(gnwPin, const g3dColor&) = 0;
    virtual void Normal(gnwPin, const g3dVector&) = 0;
    virtual void Scalar(gnwPin, float) = 0;
    virtual void Vector(gnwPin, const g3dVector&) = 0;
    virtual void Tensor(gnwPin, const g3dTensor&) = 0;


protected:

private:

    ////////////////////////
    // Hide these
    gnwNode(const gnwNode&);
    gnwNode& operator=(const gnwNode&);
    int operator==(const gnwNode&) const;
    int operator!=(const gnwNode&) const;
};

#endif  // #ifdef gnwNode_h