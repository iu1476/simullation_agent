/* -*- mode: c++ -*- */

#ifndef depGraph_h
#define depGraph_h


class omiBlkBitVect;

// Begin local includes
#include <omiIntTable.h>
#include <omiBlkBitVect.h>
#include <cowListInt.h>
#include <depGraphNode.h>


typedef depGraphNode* depGraphNodePtr;
OMIUINTTABLE_DECL(depGraphNodePtr, depGraphNodeTable);

#define dep_INVALID_NODE 0


enum depTraversalMask {
    dep_HIDE_NONE,
    dep_HIDE_SUB,
    dep_HIDE_SUPER,
    dep_HIDE_TRANSFORM
};

enum depDirectionFlag {
    dep_NEXT,
    dep_PREVIOUS,
    dep_BOTH,
    dep_REGEN
};


class depGraph
{

public:
    depGraph();
    ~depGraph();

    depGraph( const depGraph& gr);
    
    /// methods to be used for building a graph
    void Clear();
    bool AddNode(int i, cowListInt &parents, bool ignoreparent=false);
    bool AddNode(int i, cowListInt &parents, depType type,
                 bool ignoreparent=false);

    bool AddNode(int i, omiBlkBitVect & parents, bool ignoreParent=false);
    
    bool AddToSupernode(int id, int supernodeId, cowListInt& parents );
    void AddOwners(int id, omiBlkBitVect & owners);

    bool RemoveNode(int i);
    
    /// roots are not with 0 previous
    int GetAllRoots(cowListInt& ids);

    /// to get the ids contained in a supernode
    bool IsSuperNode(int id) const;
    bool GetSubNodes(int supernodeId, cowListInt& ids);

    bool IsEmpty () const { return (nodeTable_.Size() == 0);} 

    /// returns true if a cycle was found
    bool HasCycle() const;

    /// before traversal
    void SetTraversalMask( depTraversalMask f) {traversalMask_ = f;}

    /// follows the graph to get all related nodes (through adjacency)
    /// this is a GetChildren method
    void GetNext(int from, cowListInt& sortedIds) const;

    /// gets the immediate children
    const omuVarrayInt* GetImmediateNext(int from) const;

    /// this is a GetParent method
    void GetPrevious(int from, cowListInt& sortedIds) const;

    /// gets the immediate paretns
    const omuVarrayInt* GetImmediatePrevious(int from) const;

    /// gets the owner feature
    const omuVarrayInt * GetOwners(int id) const;

    /// to get edited ids and their relations, both forward and back
    omiBlkBitVect& GetEditedNodes();
    omiBlkBitVect& GetPostRegenerateEditedNodes(){return postRegenerateEditedIds_;}

    /// finds all nodes that are connected to editedIds_
    void FindConnectedNodes( omiBlkBitVect& connectedNodes,
			     depDirectionFlag d);

    // Find the connected nodes associated with the given node id
    void FindConnectedNodes( omiBlkBitVect    & connectedNodes,
                             depDirectionFlag   directionFlag,
                             int                 nodeId );

    /// returns ordered list of nodes in order of
    /// "next" dependencies
    bool FullDepthFirstSearch(cowListInt& 
			      sortedIds, bool detectCycle);

    /// returns the node type
    depType GetNodeType(int id) const;

    void Print(bool qToWIP=true) const;
private:
    /// node insertion
    bool AddNode(int i, bool ignoreparent=false);
    bool AddRelation(int from, int to);

    /// called by traversal routines
    void InitializeTraversal(depTraversalMask f);

    /// start from list of nodes passed in
    /// goes down only (uses next, not previous)
    /// returns true if a cycle was found
    bool DepthFirstSearch(cowListInt &start, 
			  cowListInt& sortedIds, bool detectCycle,
			  bool initializeTraversal = true);

    /// used by traversals
    void Visit(depGraphNode& u,
	       cowListInt& sortedIds,
	       depDirectionFlag d,
           bool checkIgnoreFlag = false); 


private:
    depGraphNodeTable nodeTable_; // 0
    depTraversalMask traversalMask_; // 32, 8
    depGraphNodeTable removedNodesTable_; // 40
    int timeCounter_; // 72, 18
    bool cycleDetected_; // 76, 76
    omiBlkBitVect editedIds_; // 80
    omiBlkBitVect postRegenerateEditedIds_; // 128

};

#endif  // #ifdef dep_Graph_h



