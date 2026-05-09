/* -*- mode: c++ -*- */
#ifndef visKViewFragment_h
#define visKViewFragment_h


//
// Begin Local Includes
//
#include <sesKViewportFragment.h>

//
// SECTION: Class definition
//

class visKViewFragment : public  sesKViewportFragment
{
public:
    visKViewFragment();
    visKViewFragment(const visKViewFragment&);
    ~visKViewFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;


    //////////////////////////////////////////////////////////////
    // Methods 

    omuPrimitive* ShowOdbElement(omuArguments& args);
    omuPrimitive* ShowOdbNode(omuArguments& args);
    omuPrimitive* ShowOdbEdge(omuArguments& args);

    omuPrimitive* GetActiveElemLabels(omuArguments& args);
    omuPrimitive* GetActiveNodeLabels(omuArguments& args);

    omuPrimitive* GetPrimVarMinMaxLoc(omuArguments& args);

    QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:

};

#endif  // #ifdef visKViewFragment_h