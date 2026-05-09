/* -*- mode: c++ -*- */
#ifndef shpShapeDictionary_h
#define shpShapeDictionary_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <utlBtreeString2Ptr.h>
#include <thrThreadSingleton.h>

// End local includes

//
// SECTION: Forward Declarations
//
class  shpShape;

//
// Class definition
//

class shpShapeDictionary : public thrThreadSingleton<shpShapeDictionary>
{
public:
    friend class thrThreadSingleton<shpShapeDictionary>;

    ~shpShapeDictionary();

    const shpShape*  GetShape( const QString& shapeName ) const;
    unsigned int NumShapeKeys() const { return shapeKeyMap.Size(); }

private:
    shpShapeDictionary();

    void BuildKey( const char* lbl, unsigned int nattrib, const unsigned int *attribs );

    void BuildModeKeys(const char* lbl, int nmode, unsigned int nattrib, const unsigned int *attribs );

    // Generate is called once on instantiation of the singleton
    // The shapeKeys tree holds a mapping for all valid element types
    void  GenerateShapeKeys();
    void  GenerateARSShapeKeys();
    void  GeneratePointShapeKeys();
    void  GenerateLineShapeKeys();
    void  GenerateTriShapeKeys();
    void  GenerateQuadShapeKeys();
    void  GenerateTetraShapeKeys();
    void  GeneratePrismShapeKeys();
    void  GenerateHexShapeKeys();

    // Mapping for all supported SAM element types (string) to
    // LongKey shape keys.
    utlBtreeString2Ptr shapeKeyMap;

    // Mapping for all current SAM element types (string) to shp_Shape
    // objects.  Only maps shapes encountered in .odb files from current
    // session
    utlBtreeString2Ptr shapeMap;
    unsigned int nextShapeIndex;
};

#endif // #ifndef shp_ShapeDictionary_h
