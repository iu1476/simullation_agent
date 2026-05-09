/* -*- mode: c++ -*- */
#ifndef skcKModelFragment_h
#define skcKModelFragment_h

//
// Begin Local Includes
//
#include <basModelFragment.h>
#include <caxStruct.h>

//
// Forward Declarations
//

//
// Class definition
//

class skcKModelFragment : public basModelFragment
{
public:
    // Constructors, Destructor

    skcKModelFragment();
    skcKModelFragment(const skcKModelFragment&);
    ~skcKModelFragment();

    omuPrimitive* SketchConstructor(omuArguments&);
    omuPrimitive* GetSketch();
    omuPrimitive* SketchFromGeometryFile(omuArguments&);
    omuPrimitive* SketchFromIges(omuArguments&);
    omuPrimitive* SketchFromAcis(omuArguments&);

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;

    omuPrimitive* IsSketcherActive();


    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

protected:

private:

    int CreateAndAddSketch(const caxBODY, const QString& name, double scale = 1.0);

    uint nextSketchId; // 640, 160
};

#endif  // #ifdef skcKModelFragment_h