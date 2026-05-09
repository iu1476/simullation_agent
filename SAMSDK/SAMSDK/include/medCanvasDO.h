/* -*- mode: c++ -*- */
#ifndef medCanvasDO_h
#define medCanvasDO_h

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


class medCanvasDO
{
public:

    medCanvasDO();
    virtual ~medCanvasDO();

    virtual void Draw(gdrRenderer&) const;

private:
    
    //////////////////////////
    // Hidden
    medCanvasDO(const medCanvasDO&);
    medCanvasDO& operator=(const medCanvasDO&);
    int operator==(const medCanvasDO&) const;
    int operator!=(const medCanvasDO&) const;
};



#endif  // #ifdef medCanvasDO_h
