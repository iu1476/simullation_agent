/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pyoCatalogRegistryNode.h
// 
// Description:
//
//     This class is a node in a tree of current pyo_Catalog objects
//     and is used when an object is deleted.
//
//     When an object in the object model is deleted, this
//     class is used to mark as "stale" any interface objects
//     that refer to that object.
//
//     This class is used by pyoCatalogRegistry.
//

#ifndef pyoCatalogRegistryNode_h
#define pyoCatalogRegistryNode_h

//
//Begin Local Includes
//

#include <cowList.h>
#include <cowMapString2ListString.h>
#include <omiBtree.h>
#include <omiSingleton.h>
#include <pyoCatalogObject.h>

//
// Local Declarations
//


typedef pyoCatalogObject* pyoCatalogObjectPtr;
COWLIST_ITER_DECL(pyoCatalogObjectPtr, pyoCatalogObjectList);

struct pyoCatalogRegistryNode;
typedef pyoCatalogRegistryNode* pyoCRNodePtr;
OMIBTREE_DECL(QString, pyoCRNodePtr, pyoPath2CRNode);
OMIBTREE_DECL(pyoCatalogObjectPtr, pyoCRNodePtr, pyoCatalogObject2CRNode);

// for debugging only
typedef pyoCatalogObjectList* pyoCatalogObjectListPtr;
COWMAP_SORTED_ITER_DECL(QString, pyoCatalogObjectList, cowMapString2pyoCatalogObjectList);

// Node for storing a list of pyoCatalogObject ptrs
class pyoCatalogRegistryNode
{
public:
    pyoCatalogRegistryNode(const QString& name,
                            pyoCRNodePtr parent);
    virtual ~pyoCatalogRegistryNode();
    
    void Add(pyoCatalogObjectPtr);
    void Remove(pyoCatalogObjectPtr);

    int MarkAsStale();

    QString GetPath() const;
    
    void AddChild(const QString& name, pyoCRNodePtr childNode);
    
    int NumObjects() { return m_catalogList4path.Length(); }

    // Two access methods used to implement CatalogRegistry::ChangeKey
    const pyoCatalogObjectList &ConstGetCatObjList() { return m_catalogList4path; }
    pyoPath2CRNode &GetChildMap() { return m_childMap; }

    // for debugging only
    static void PrintNodeMap(pyoPath2CRNode nodeMap, QString msg="",
                             bool showPath=false, bool withCatObj=false);
    
private:    
    // the name this node represents - build path by adding this to parent
    QString m_name;
    // map of childName to CRNode
    pyoPath2CRNode  m_childMap;
    // need the parent so child can remove itself from parent
    pyoCRNodePtr m_parent;
    // list of pyoCatalogObject ptrs
    pyoCatalogObjectList m_catalogList4path;
};
    

#endif // pyo_CatalogRegistryNode_h

