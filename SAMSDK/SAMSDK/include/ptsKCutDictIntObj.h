/* -*- mode: c++ -*- */
#ifndef ptsKCutDictIntObj_h
#define ptsKCutDictIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omiTypes.h>
#include <omuDictIntObjInst.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class dgpKScene;

//
// SECTION: Class definition
//

class ptsKCutDictIntObj : public omuDictIntObjStrABC
{
public:

    // Constructors, Destructor
    ptsKCutDictIntObj();
    ptsKCutDictIntObj(const omuShortcut&, dgpKScene* sc);
    ptsKCutDictIntObj(const ptsKCutDictIntObj& copy);
    ~ptsKCutDictIntObj();

    // Used for dynamic typing.
    static const char* TypeName();

    //
    // Mapping (dictionary) Interface
    //

    // Get the length of the map
    int Length() const;

    // Get a value based on the key  (i.e dictionary['key'])
    omuPrimitive* Subscript(const QString& key) const;

    // Assign to a key in the dictionary  (i.e. dictionary['key']=val)
    // This operation is not allowed
    int Assign(const QString& key, omuPrimitive* value);

    // remove a key (i.e. del dictionary['key'])
    // This operation is not allowed
    int Remove(const QString& key);

    cowListString  Keys() const;

    // Rename a key.
    omuPrimitive* ChangeKey(const QString& oldKey, const QString& newKey);

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // calculate summary to populate path manager 
    virtual omuPrimitive* Summary() const;
private:
    dgpKScene* scene;
};

#endif  // #ifdef ptsKCutDictIntObj_h