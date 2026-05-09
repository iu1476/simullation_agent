/* -*- mode: c++ -*- */
#ifndef dbgKViewFragment_h
#define dbgKViewFragment_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <sesKViewportFragment.h>
//
// SECTION: Forward declarations 
//
class brpHitRecord;
class bmgHitRecord;
class gdyEditor;
class ftrFeatureList;

//
// SECTION: Class definition
//

class dbgKViewFragment : public  sesKViewportFragment
{
public:
    dbgKViewFragment();
    dbgKViewFragment(const dbgKViewFragment&);
    ~dbgKViewFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;


    //////////////////////////////////////////////////////////////
    // Methods 

    // Geometry entities
    omuPrimitive* ShowVertex(omuArguments& args);
    omuPrimitive* ShowEdge(omuArguments& args);
    omuPrimitive* ShowFace(omuArguments& args);
    omuPrimitive* ShowCell(omuArguments& args);

    // Datum
    omuPrimitive* ShowDatum(omuArguments& args);

    // Mesh entities
    omuPrimitive* ShowNode(omuArguments& args);
    omuPrimitive* ShowElemEdge(omuArguments& args);
    omuPrimitive* ShowElemFace(omuArguments& args);
    omuPrimitive* ShowElement(omuArguments& args);

    // IP
    omuPrimitive* ShowIP(omuArguments& args);

    // Set
    omuPrimitive* ShowSet(omuArguments& args);

    omuPrimitive* SetColor(omuArguments& args);
    omuPrimitive* SetInteger(omuArguments& args);
    omuPrimitive* SetDouble(omuArguments& args);

    QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

private:

    bool BrpHighlight(const brpHitRecord& rec, bool tf);
    bool BmeHighlight(const bmgHitRecord& rec, bool tf);
    bool CheckClientData();

    gdyEditor* editor;
    const ftrFeatureList* flist;
};

#endif  // #ifdef dbgKViewFragment_h
