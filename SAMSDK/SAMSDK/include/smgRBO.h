/* -*- mode: c++ -*- */
#ifndef smgRBO_h
#define smgRBO_h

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

class gdrRenderer;

//
// Class definition
//

class smgRBO
{
public:
    smgRBO() {}
    virtual ~smgRBO();
    virtual void Sketch(gdrRenderer&) const;
};

#endif  // #ifdef smgRBO_h