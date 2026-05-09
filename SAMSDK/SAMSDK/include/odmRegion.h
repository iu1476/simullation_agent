#ifndef odmRegion_h
#define odmRegion_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <bmeFEMElemList.h>
#include <bmeFEMNodeList.h>
#include <odmKeyRef.h>
#include <odmRegionKey.h>

//
// SECTION: Forward declarations
//
class rgnCRegion;
class odmInstance;

//
// SECTION: Class definition
//


///////////////////////////////////////////////////////////////////////////////

/**
 *  This class is used to define regions.
 *
 *  When constructed with an odiKMesh input parameter, the element class regions
 *  on the ODB will be used to define the boundaries.
 *
 *  The constructor which takes an odmInstance pointer will construct regions
 *  from section assignment definitions.
 *
 *  The constructor which takes an array of bmeFEMElemList is used to created
 *  region definition from the array of element lists
 */

enum odmRegionCompletenessEnm
{
    odm_REGION_EMPTY,
    odm_REGION_PARTIAL,
    odm_REGION_FULL
};

struct odmInstanceRegions
{
    bmeFEMElemList** elemListArray; // 0, 0
    int numElemLists; // 8£¬ 1

    odmInstanceRegions()
        :   elemListArray(0),
            numElemLists(0)
    {

    }
};


class odmRegion
{
public:
    /// Construct a region from a mesh
    odmRegion(
        const odmRegionKey& key,
        const odmInstance* inst,
        bool process = true,
        bool fromMesh = false
    ); ///< Extract element regions from section assignments

    virtual ~odmRegion();

    const odmInstance* getInstance() const { return m_instance; }

    /// Get the total number of regions
    int numTotalRegions() const;

    /// Get the number of valid regions
    int numRegions() const { return m_numRegions; }

    /// Get the region containing the element (mesh-based index)
    int getElementRegion(int element) const;

    /// Get the region containing the element (element class-based index)
    int getElementRegion(int eClass, int eInClass) const;

    /// Returns true if node is shared by multiple regions
    bool isShared(int node) const;

    /// Retuns the number of regions containing the node (will return 1 or more)
    int numIncludedRegions(int node) const;

    /// Returns the maximum number of regions shared by a node
    int maxIncludedRegions() const { return m_maxNodalRegions; }

    /// Get the region(s) containing the node
    const int* getNodalRegions(int node) const;

    /// Returns the jag data index. 
    // If the node is known to exist in only a single region, the region param is not required.
    int getNodalRegionIndex(int node, int region = -1) const;

    /// Returns the dataset index for the requested element node
    int getElementNodeIndex(int eClass, int eInClass, int elemNode) const;

    /// Given the nodal region index, return the node and region
    bool getNodeAndRegion(int index, int& node, int& region) const;

    /// Returns the number of entries in a dataset consisting of the nodal region values
    int getNodalRegionSize() const { return m_nRegionNodes; }

    /// Returns the number of elements in a region
    int numElements(int rgn) const { return m_elementList[rgn]->BitCount(); }

    /// Returns the total number of elements
    int numElements() const { return m_numElements; }

    // Returns the number of nodes in a region
    int numNodes(int rgn) const { return m_nodeList[rgn]->BitCount(); }

    /// Returns the total number of nodes
    int numNodes() const { return m_numNodes; }

    /// Returns the elements in a region
    const bmeFEMElemList& constGetRegionElements(int rgn) const { return *(m_elementList[rgn]); }

    /// Returns the nodes in a region
    const bmeFEMNodeList& constGetRegionNodes(int rgn) const { return *(m_nodeList[rgn]); }

    /// Returns the elements that are not in a region
    const bmeFEMElemList& constGetNoRegionElements() const { return *m_noValueElementList; }

    /// Returns the nodes that are not in a region
    const bmeFEMNodeList& constGetNoRegionNodes() const { return *m_noValueNodeList; }

    /// Returns the element class, element and element location for the specified index
    /// NOTE: The nodal region index may not be a one-to-one mapping to the element location
    ///       The first one found is returned
    bool getElementLoc(int index, unsigned int& eClass, unsigned int& elemInClass, int& elemLoc) const;

    virtual bool isUserRegion() const { return false; }

    bool hasElementsWithoutRegion() const;

    /// For debug
    void dump() const;

protected:
    /// Extract regions from section assignements
    void extractRegions();

    /// Extract regions from mesh
    void processMesh();

    /// check each current region and potentially decompose based on feature
    /// angles between shells & membranes
    void addFeatureRegions();

    void createMaps();

private:

    /// Unimplemented copy constructor
    odmRegion(const odmRegion&);

    /// Unimplemented assignment operator
    odmRegion& operator=(const odmRegion& rhs);


protected:
    const odmInstance* m_instance; // 8, 1 
    int m_nRegionNodes; // 16, 4
    int m_numNodes; // 20, 5
    int m_numElements; // 24, 6
    int m_numRegions; // 28, 7
    int m_maxNodalRegions; // 32, 8

    int* m_jagNodeMap; // 40, 5
    int* m_jagRegionMap; // 48, 6
    int* m_elementRegionMap; // 56, 7

    bmeFEMNodeList** m_nodeList; // 64, 8
    bmeFEMElemList** m_elementList; // 72, 9

    bmeFEMNodeList* m_noValueNodeList; // 80, 10
    bmeFEMElemList* m_noValueElementList; // 88, 11
    odmRegionKey m_regionKey; // 96
};

typedef odmRegion* odmRegionPtr;
OMIBTREE_DECL(odmKeyRef, odmRegionPtr, odmRegionTree);


#endif // #ifndef odmRegion_h