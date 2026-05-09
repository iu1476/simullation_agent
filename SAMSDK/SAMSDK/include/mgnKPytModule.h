/* -*- mode: c++ -*- */
#ifndef mgnKPytModule_h
#define mgnKPytModule_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <pyoModule.h>
#include <omuPrimEnum.h>
#include <mutMesherTypes.h>

//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class asoK_Assembly;

//
// Class definition
//

class mgnKPytModule : public pyoModule
{
  public:
    // Constructors, Destructor

    mgnKPytModule();
    ~mgnKPytModule();

    virtual void DefineConstants();


    // create element type object
    omuPrimitive* ElemType(omuArguments &args);


// The following functions are used in debugging the mesh module.

// Delaunay triangulate a face
    omuPrimitive* DelTriFaceNo(omuArguments &args);

// Generate the MAT on a face
    omuPrimitive* GenMatFaceNo(omuArguments &args);

// Remove the MAT from the display
    omuPrimitive* RemoveMatDisplay();

    



  protected:

  private:
    //
    // Members
    //
};


#endif  // #ifdef mgnKPytModule_h

