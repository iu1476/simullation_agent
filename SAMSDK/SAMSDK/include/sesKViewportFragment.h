/* -*- mode: c++ -*- */
#ifndef sesKViewportFragment_h
#define sesKViewportFragment_h

//
// Begin Local Includes
//
#include <omuFragment.h>
#include <sesKViewportIntObj.h>
#include <sesKViewExtensionShortcut.h>

//
class sesKViewportIntObj;
// Class definition
//

class sesKViewportFragment : public omuFragment<sesKViewportIntObj>
{
public:
    virtual ~sesKViewportFragment();

    //
    // Set the id of the viewport.
    //
    void SetViewportID(int _id);

    const omuShortcut& BaseShortcut() const { return viewSC; }


protected:
    // Constructors, Destructor
    sesKViewportFragment() : id(0) {}

    int id;

private:
    sesKViewExtensionShortcut  viewSC;
};

#endif  // #ifdef sesKViewportFragment_h
