/* -*- mode: c++ -*- */
#ifndef gnwPrimitive_h
#define gnwPrimitive_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <gnwVBuffer.h>

//
// Forward declarations
//

//
// Class definition
//


class gnwPrimitive
{
public:

    gnwPrimitive();
    gnwPrimitive(const gnwPrimitive&);
    gnwPrimitive& operator=(const gnwPrimitive&);
    ~gnwPrimitive() {}

    /////////////////////////////////
    // Buffer Size. This buffer size is large enough to hold the vertexes
    //              of any linear primitive (point -> Hex) + any vertexes
    //              constructed during busting and subdivision.
    enum { bufSz = 63 };

    /////////////////////////////////
    // The index map. 
    //
    // This maps the logical order of vertices to the current physical order. 
    // Assembly of primitives often rearanges the physical order. Busting can
    // also rearrange the physical order (by introducing new vertexes).
    //
    // DNOTE: WARNING: ALWAYS use this map when indexing the buffer storage
    //                 NEVER index the buffer storage directly
    //
    // EXAMPLES:
    //
    // CORRECT:    v[idx[0]];
    // INCORRECT:  v[0];
    //
    // The inline access method below does this automatically, but is not
    // always usable since many compilers will not inline expand a method
    // that is called twice in a expression (ugh). Since access performance
    // of this buffer is most critical to gnw, public access to the data
    // members must also be allowed.

    /////////////////////////////////
    // The vertex map
    gnwIdx idx[bufSz]; // 0, 

    /////////////////////////////////
    // The vertexes
    gnwVBuffer v[bufSz]; // 252



    /////////////////////////////////
    // Access method (index mapping done automatically
    gnwVBuffer& operator[](gnwIdx i) { return v[idx[i]]; }
    const gnwVBuffer& operator[](gnwIdx i) const { return v[idx[i]]; }

    /////////////////////////////////
    // The Swap utility
    void Swap(gnwIdx a, gnwIdx b) 
    {
        idx[a] ^= idx[b]; idx[b] ^= idx[a]; idx[a] ^= idx[b];
    }


private:

    /////////////////////////////
    // Hidden: explicitly
    int operator==(const gnwPrimitive&) const;
    int operator!=(const gnwPrimitive&) const;
};



#endif  // #ifdef gnwPrimitive_h