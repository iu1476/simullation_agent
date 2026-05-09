/* -*- mode: c++ -*- */
#ifndef gnwRemapNode_h
#define gnwRemapNode_h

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

//
// Class definition
//

class gnwRemapNode : public gnwNode
{
public:

    gnwRemapNode();
    ~gnwRemapNode();

    void Connect(gnwNode*);

    ////////////////////////
    // 'Swap' exchanges the roles of the given pins. For example,
    // Swap(0, 1, gnwVectorStream) causes data on pin 1 to be moved (mapped)
    // to pin 0 and visa-versa for the vector stream.
    //
    // The 'Reset' methods return the mappings to identity.
    // 'MapPin' returns a current pin mapping.
    // Example: remapNode->Swap(0, 1, gnwVectorStream)
    //          pin = remapNode->MapPin(0, gnwVectorStream);
    //          Assert(pin == 1); // This assertion will not fail.
    //
    // DNOTE: WARNING: Clients of this class should check to see how many
    //                 pins are available for a given stream. This class
    //                 throws an exception if inappropriate pins are specified

    void Reset();
    void Reset(gnwDataStreamEnum);
    void Swap(gnwPin, gnwPin, gnwDataStreamEnum);
    gnwPin MapPin(gnwPin, gnwDataStreamEnum) const;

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

private:

    gnwNode* next;

    gnwPin ordMap[gnwNumOrdinalPins];
    gnwPin cardMap[gnwNumCardinalPins];
    gnwPin bMap[gnwNumBoolPins];
    gnwPin cMap[gnwNumColorPins];
    gnwPin nMap[gnwNumNormalPins];
    gnwPin sMap[gnwNumScalarPins];
    gnwPin vMap[gnwNumVectorPins];
    gnwPin tMap[gnwNumTensorPins];

    void SwapPins(gnwPin, gnwPin, gnwPin map[]);

    ////////////////////
    // Hide these
    gnwRemapNode(const gnwRemapNode&);
    gnwRemapNode& operator=(const gnwRemapNode&);
    int operator==(const gnwRemapNode&) const;
    int operator!=(const gnwRemapNode&) const;
};


#endif  // #ifdef gnwRemapNode_h