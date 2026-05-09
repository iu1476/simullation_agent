/* -*- mode: c++ -*- */
#ifndef cnvKDictIntObj_h
#define cnvKDictIntObj_h

//
// Begin Local Includes
//

#include <cowListString.h>
#include <omuDictIntObjInst.h>
#include <sesCPostIdMap.h>

//
// Forward Declarations
//

class omuPrimitive;
class omuPrimList;
class omuArguments;
class QString;

//
// Class definition
//

class cnvKDictIntObj : public omuDictIntObjStrABC
{
public:
    // Constructors, Destructor
    cnvKDictIntObj(const omuShortcut&, sesCPostNameInfo::PostType _type);
    ~cnvKDictIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;         // Get the length of the map

    virtual cowListString Keys() const;
    virtual omuPrimList* Values() const;

    omuPrimitive* Subscript(   // get a value based on the key
        const QString& key   // i.e dictionary['key']
    ) const;

    int Assign(                 // assign to a key in the dictionary
        const QString& key,  // i.e. dictionary['key']=5
        omuPrimitive* value    // not allowed
    );

    int Remove(                 // remove a key
        const QString& key  // i.e. del dictionary['key']
    );                      // not allowed

//  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
private:
    sesCPostNameInfo::PostType postType;

};

#endif  // #ifdef cnvKDictIntObj_h