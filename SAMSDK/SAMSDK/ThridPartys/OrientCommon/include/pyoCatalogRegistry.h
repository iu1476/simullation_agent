/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pyoCatalogRegistry.h
// 
// Description:
//
//     This class maintains a list of current pyo_Catalog objects
//     (as borrowed pointers) and is used when an object is deleted
//     from the object model.
//
//     An tree of pyoCatalogRegistryNode objects is maintained.
//
//     This class is a singleton.
//

#ifndef pyoCatalogRegistry_h
#define pyoCatalogRegistry_h

//
//Begin Local Includes
//
#include <omiSingleton.h>
#include <pyoCatalogObject.h>
#include <pyoCatalogRegistryNode.h>

//
// Local Declarations
//

class pyoCatalogRegistry : public omiSingleton<pyoCatalogRegistry>
{
public:
    pyoCatalogRegistry();
    ~pyoCatalogRegistry();

    // Add a CatalogObject to the list
    void Add(pyoCatalogObjectPtr);
    
    // Remove a CatalogObject from the list
    void Remove(pyoCatalogObjectPtr);
    
    // Mark other CatalogObjects with the same path as "deleted"
    int MarkAsStale(const QString& path);
    int MarkAsStaleKey(const QString& path, const QString& key);
    int MarkAsStaleIndex(const QString& path, int index);
    int MarkAsStaleAttr(const QString& path, const QString& attr);
    void callDeleteObjectCallback(const QString& path);

    // When a dict key is changed, the node name needs to change,
    //     and the child entry in the parent node.
    void ChangeKey(const QString& path,
                   const QString& fromName,
                   const QString& toName);
    void ChangeKey(const QString& path,
                   PyObject *args,
                   PyObject *keywords);

    void SetCustomDataStatus(QString path, int status);

private:
    friend class omiSingleton<pyoCatalogRegistry>;

    // map of object path to CRNode holding list of catalog objects
    pyoPath2CRNode catalogMap; // 0, 0
    // map of catalog object to CRNode for use in Add & Remove
    pyoCatalogObject2CRNode crNodeMap; // 24, 24

    void PutNewObjectsIntoMap();
    void RemoveCatObjFromNode(pyoCRNodePtr currentNode);
    void PrintMaps();

    // Define flags
    pyoCRNodePtr NEW_OBJECT; // 48, 6
    pyoCRNodePtr ORPHAN_OBJECT; // 56, 7
};
    
#endif // pyoCatalogRegistry_h

