/* -*- mode: c++ -*- */
#ifndef g3dTensor_h
#define g3dTensor_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

//
// Forward declarations
//

//
// Class definition
//


class g3dTensor
{
public:

    // TODO: implement g3dTensor

    g3dTensor();
    g3dTensor(const g3dTensor&) {}
    ~g3dTensor();

    g3dTensor& operator=(const g3dTensor&) { return *this; }
    int operator==(const g3dTensor&) const { return 1; }
    int operator!=(const g3dTensor&) const { return 0; }

private:
};


#endif  // #ifdef g3dTensor_h