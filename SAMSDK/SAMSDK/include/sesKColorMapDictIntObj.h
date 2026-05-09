/* -*- mode: c++ -*- */
#ifndef sesKColorMapDictIntObj_h
#define sesKColorMapDictIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>
#include <sesCVpContext.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class sesCVpContext;
class smgSceneColor;

//
// SECTION: Class definition
//

class sesKColorMapDictIntObj : public omuDictIntObjStrABC
{
public:
    sesKColorMapDictIntObj(const omuShortcut&,
        smgSceneColor* color,
        sesCVpContext ctx);
    sesKColorMapDictIntObj(const sesKColorMapDictIntObj& copy);
    ~sesKColorMapDictIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    //
    // Mapping (dictionary) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive* Subscript(	// get a value based on the key
        const QString& key 	// i.e dictionary['key']
    ) const;

    int Assign(			// assign to a key in the dictionary
        const QString& key,	// i.e. dictionary['key']=5
        omuPrimitive* value); // not allowed

    int Remove(			// remove a key
        const QString& key);	// i.e. del dictionary['key']
    // not allowed

    cowListString Keys() const;	// return list of keys in dictionary

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

private:
    sesCVpContext _vpCtx; // 584, 73
    smgSceneColor* _sceneColor; // 1200, 150
};

#endif  // #ifdef sesKColorMapDictIntObj_h