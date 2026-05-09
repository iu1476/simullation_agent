/* -*- mode: c++ -*- */
#ifndef gnwVBuffer_h
#define gnwVBuffer_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <gnwTypes.h>
#include <g3dPoint.h>
#include <g3dColor.h>
#include <g3dVector.h>
#include <g3dTensor.h>

//
// Forward declarations
//

//
// Class definition
//


class gnwVBuffer
{
public:

    gnwVBuffer();
    gnwVBuffer(const gnwVBuffer&);
    gnwVBuffer& operator=(const gnwVBuffer&);
    ~gnwVBuffer();


    /////////////////////////////////
    // The vertex
    g3dPoint vertex; // 0, 0

    /////////////////////////////////
    // Parallel arrays (pins) of data.
    int ordinal[gnwNumOrdinalPins]; // 16, 4 ; 20, 5
    uint cardinal[gnwNumCardinalPins];  // 24, 6 ; 28, 7
    bool boolean[gnwNumBoolPins]; // 32
    g3dColor color[gnwNumColorPins]; // 36, 9; 40, 10; 44, 11; 48, 12
    g3dVector normal[gnwNumNormalPins]; // 52, 13
    float scalar[gnwNumScalarPins]; // 64
    g3dVector vector[gnwNumVectorPins]; // 76, 19
    g3dTensor tensor[gnwNumTensorPins]; // 112

private:

    //////////////////////////////
    // Hidden
    int operator==(const gnwVBuffer&) const;
    int operator!=(const gnwVBuffer&) const;
};

#endif  // #ifdef gnwVBuffer_h