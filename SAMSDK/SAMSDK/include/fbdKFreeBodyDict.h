/* -*- mode: c++ -*- */
#ifndef fbdKFreeBodyDict_h
#define fbdKFreeBodyDict_h

//
// Begin Local Includes
//
#include <fbdKFreeBody.h>
#include <cowListString.h>
#include <cowBtree.h>

COWBTREE_DECL(QString, fbdKFreeBody, fbdKFreeBodyMap);

//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition
//

class fbdKFreeBodyDict
{
public:
    // Create FreeBody
    void Create(const QString& freeBodyName, const fbdKFreeBody* freeBody);

    void Create(const QString& freeBodyName, fbdCCreateMethodEnm,
        const expLeaf* elements, const expLeaf* nodes,
        fbdCSummationLocationEnm);

    // Surface
    void Create(const QString& freeBodyName, fbdCCreateMethodEnm,
        const expLeaf* surface, fbdCSummationLocationEnm);

    //
    // Get a freeBody by index
    const fbdKFreeBody* Retrieve(const QString& freeBodyName) const;
    fbdKFreeBody* RetrieveNonConst(const QString& freeBodyName);

    //
    // Update the freeBody
    bool Update(const QString& freeBodyName,
        const fbdKFreeBody& freeBody);

    // Delete a freeBody
    bool Delete(const QString& freeBodyName);

    // Rename a freeBody
    void Rename(const QString& oldFreeBodyName, const QString& newFreeBodyName);

    // Check for membership of freeBody
    bool IsMember(const QString& freeBodyName) const { return  map.IsMember(freeBodyName); }

    // Return  characteristics of dictionary
    unsigned int Size() const { return map.Size(); }
    cowListString Keys() const;

    fbdKFreeBodyDict();
    ~fbdKFreeBodyDict();

private:
    fbdKFreeBodyMap map;
};

#endif  // #ifdef fbdKFreeBodyDict_h