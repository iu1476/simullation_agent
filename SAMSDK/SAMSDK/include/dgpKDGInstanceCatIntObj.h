/* -*- mode: c++ -*- */
#ifndef dgpKDGInstanceCatIntObj_h
#define dgpKDGInstanceCatIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <dgbKDGInstanceCatIntObj.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgpKDisplayGroupInstanceCat;

//
// SECTION: Class definition
//

class dgpKDGInstanceCatIntObj : public dgbKDGInstanceCatIntObj
{
public:
    // Constructors, Destructor
    dgpKDGInstanceCatIntObj(const omuShortcut&);
    dgpKDGInstanceCatIntObj(const omuShortcut&, int vpId, const QString& lyrName);
    dgpKDGInstanceCatIntObj(const dgpKDGInstanceCatIntObj& copy);
    virtual ~dgpKDGInstanceCatIntObj();

    // Used for dynamic typing.
    static const char* TypeName();

    //
    // Mapping (dictionary) Interface
    //

    // Get the length of the map
    int Length() const;

    // Get a value based on the key  (i.e dictionary['key'])
    omuPrimitive* Subscript(const QString& key) const;

    cowListString  Keys() const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const = 0;

protected:
    virtual const dgpKDisplayGroupInstanceCat* ConstDGCat() const = 0;
    virtual dgpKDisplayGroupInstanceCat* DGCat() const = 0;
};

#endif  // #ifdef dgpKDGInstanceCatIntObj_h