/* -*- mode: c++ -*- */
#ifndef gmeMeshModifier_h
#define gmeMeshModifier_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <cowList.h>
#include <cowListInt.h>
#include <QString>
#include <gdyCompositeHit.h>

//
// SECTION: Forward Declarations
//

class bmeMesh;
class bmeFEMElemList;


class gmeMeshModifier
{
public:
    gmeMeshModifier(bmeMesh* mesh);
    ~gmeMeshModifier();

    // delete nodes and those elements that were attached to these nodes
    void DeleteNodesWithAssociatedElements(cowListInt& node_list,
        cowListInt& associated_elements);

    // delete nodes, the associated elements will not be deleted
    void DeleteNodes(cowListInt& node_list, bool rewireElements = true);

    // delete elements, no referenced nodes will be deleted
    void DeleteElements(cowListInt& element_list);

    // identify and remove duplicate elments
    void RemoveDuplicateElements(uint* element_mapping);

    // remove duplicate elments
    void RemoveDuplicateElements(bmeFEMElemList& elems_to_remove);

    void IdentifyDuplicateElements(uint* element_mapping, bmeFEMElemList& elems_to_remove);

    // if the nodes in node_list are deleted and the attached elements will also be deleted,
    // this function returns those nodes that will become unreferenced
    // The function returns the number of unreferenced elements
    int GetUnreferencedNodesAfterNodeDeletion(gdyCompositeHit& node_list, cowListInt& unreferenced_nodes);


    // if the elements in the element list are deleted, this function returns those nodes that 
    // become unreferenced
    int GetUnreferencedNodesAfterElementDeletion(gdyCompositeHit& element_list, cowListInt& unreferenced_nodes);

    // get those elements that are associated to the nodes in node_list
    // the function returns the number of associated elements
    int GetAssociatedElements(gdyCompositeHit& node_list, cowListInt& associated_elements);

    // populates an array of integers that contains the new indeces in the table of nodes in bme for
    // those nodes that will not be be deleted. For those nodes that will be deleted, the element of 
    // the array will be -1 
    // It is used by the DeleteNodes and DeleteElements function
    void CreateNodeMap(int* node_map);

    // invalidate mesh data and calculate face list
    void UpdateData() const;

    // size of node map array
    int SizeOfNodeMapArray() const;

    // returns a pointer to the internal node map array
    int* GetNodeMap() const;


private:
    bmeMesh* _mesh; // 0, 0
    // map array that contains new positions  in the table of node datar nodes after 
    // node deletion
    // If a node is deleted, the value of the array at this position is -1
    int* _node_mapping_array; // 8, 1
    int* _elem_mapping_array; // 16, 2

    // delete elemements that are associated to nodes that also will be
    // deleted. In the node mapping array an information should be provided
    // about what will be the the new position of those nodes that will not be deleted
    // Using this it is possible to delete rows from the connectivity
    // table and to modify the connectivity table in the same loop
    void DeleteElementsInternal(cowListInt& element_list);

    void UpdateSkinIndices(const bmeFEMElemList& elemsToBeDeleted);

};

#endif  // #gmeMeshModifier_h