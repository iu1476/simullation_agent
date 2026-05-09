/* -*- mode: c++ -*- */
#ifndef bmgShapeDictionary_h
#define bmgShapeDictionary_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <omiSingleton.h>


//
// SECTION: Forward Declarations
//
class shpShape;
class bmgShape;


//
// Class definition
//

class bmgShapeDictionary : public omiSingleton<bmgShapeDictionary>
{
public:
    friend class omiSingleton<bmgShapeDictionary>;

    ~bmgShapeDictionary();

    const bmgShape* GetShape(const shpShape* shape) const;

private:
    bmgShapeDictionary();
    int numAlloc; //number of shapes currently allocated
    bmgShape** theShapes; // array of bmgShapes

};

#endif // #ifndef bmgShapeDictionary_h