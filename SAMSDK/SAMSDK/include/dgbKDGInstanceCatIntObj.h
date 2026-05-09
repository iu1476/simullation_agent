/* -*- mode: c++ -*- */
#ifndef dgbKDGInstanceCatIntObj_h
#define dgbKDGInstanceCatIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuDictIntObjInst.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//

class dgbKDGInstanceCatIntObj : public omuDictIntObjStrABC
{
public:
    // Constructors, Destructor
    dgbKDGInstanceCatIntObj(const omuShortcut&);
    dgbKDGInstanceCatIntObj(const omuShortcut&, int vpId, const QString& lyrName);
    dgbKDGInstanceCatIntObj(const dgbKDGInstanceCatIntObj& copy);
    virtual ~dgbKDGInstanceCatIntObj();

    // Used for dynamic typing.
    static const char* TypeName();

    //
    // Mapping (dictionary) Interface
    //

    // Get the length of the map
    virtual int Length() const = 0;

    // Get a value based on the key  (i.e dictionary['key'])
    virtual omuPrimitive* Subscript(const QString& key) const = 0;

    // Assign to a key in the dictionary  (i.e. dictionary['key']=5)
    // This operation is not allowed
    int Assign(const QString& key, omuPrimitive* value);

    // remove a key (i.e. del dictionary['key'])
    // This operation is not allowed
    int Remove(const QString& key);

    virtual cowListString  Keys() const = 0;

    virtual omuPrimitive* Summary() const;

    // Rename a key.
    omuPrimitive* ChangeKey(const QString& oldKey, const QString& newKey);

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const = 0;

protected:
    int vpId; // 584, 146
    QString layerName; // 592, 74; // 600, 75
};

#endif  // #ifdef dgbKDGInstanceCatIntObj_h