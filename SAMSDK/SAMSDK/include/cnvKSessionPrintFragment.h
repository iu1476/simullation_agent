/* -*- mode: c++ -*- */
#ifndef cnvKSessionPrintFragment_h
#define cnvKSessionPrintFragment_h

//
// Begin Local Includes
//
#include <sesKSessionFragment.h>

//
// Forward declarations 
//
class omuPrimitive;
class omuPrimTuple;

//
// Class definition
//

class cnvKSessionPrintFragment : public  sesKSessionFragment
{
public:
    // Constructors, Destructor

    cnvKSessionPrintFragment();
    ~cnvKSessionPrintFragment();

    //
    // Overridden virtual copy constructor
    //
    virtual omuPrimitive* Copy() const;

    //////////////////////////////////////////////////////////////
    // Picture Commands Methods
    omuPrimitive* PrintToFile(omuArguments&);
    omuPrimitive* PrintToPrinter(omuArguments&);
    omuPrimitive* writeVrmlFile(omuArguments&);
    omuPrimitive* write3DXMLFile(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* PrintOptions();
    omuPrimitive* PsOptions();
    omuPrimitive* EpsOptions();
    omuPrimitive* PngOptions();
    omuPrimitive* TiffOptions();
    omuPrimitive* PageOptions();
    omuPrimitive* SvgOptions();

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments& args) const;

protected:

private:
    void GetCanvasObjectsIDs(
        omuPrimTuple* pCanvasObjects,
        int** ppnCanvasObjectIDs,
        int* pnCanvasObjectsCount
    ) const;
    // Returns an array of canvas object integer ids corresponding
    // to the objects passed in, and the number of ids on that array.

};

#endif  // #ifdef cnvKSessionPrintFragment_h