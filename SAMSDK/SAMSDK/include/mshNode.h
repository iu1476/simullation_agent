/* -*- mode: c++ -*- */
#ifndef mshNode_h
#define mshNode_h

//
// Forward Declarations
//

class mshNode;

//
// Includes
//

// Begin local includes

#include <mshTypes.h>
#include <typTypeTag.h>
#include <idbUtils.h>

//
// Forward decleration
// 
class mshNodeData;


//
// Constants
//

//
// Class definition
//


class mshNode
{
public:
    //
    // Friends
    //

    friend class mshNodeData;

    //
   // Constructors, Destructor
   //
    mshNode();
    mshNode(const mshNode&);
    mshNode(const float, const float, mshMeshNodeType);
    ~mshNode();

    //
    // Operators 
    //
    mshNode& operator=(const mshNode&);
    bool operator==(const mshNode&) const;
    bool operator!=(const mshNode&) const;

    //
    // Member functions
    //

    void SetData(const float px, const float py);
    void SetData(const float px, const float py, mshMeshNodeType this_type);
    void SetNodeType(mshMeshNodeType this_type) { nodeType = this_type; }

    void GetData(float& px, float& py) const;
    void GetData(float& px, float& py, mshMeshNodeType& this_type) const;

    // test whether two nodes are equal within a tolerance
    bool AreNodesEqual(const mshNode& node,
        const float tol = 1.0E-6) const;

    float ParamX() const { return paramX; }
    float ParamY() const { return paramY; }
    bool ParamSet() const { return paramSet; }

    mshMeshNodeType NodeType() const { return nodeType; }

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    mshNode* DeepCopy() const 
    {
        return (mshNode*)DDBDeepCopyPtr(this, DynTypeId());
    }
    //
    // Variables.  MUST be declared const since they're public
    //

protected:

private:

    // parametric coordinates of a node on a surface
    float paramX, paramY; // 8, 2; 12, 3

    bool paramSet; // 16, 16

    // flag indicating the classification of the node wrt to the boundary 
    // of the geometry
    mshMeshNodeType nodeType; // 20, 5
};


#endif  // #ifdef mshNode_h