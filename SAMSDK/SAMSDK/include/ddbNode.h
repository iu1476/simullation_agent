/* -*- mode: c++ -*- */
#ifndef ddbNode_h
#define ddbNode_h
// Begin local includes
#include <ddbNodeData.h>
#include <cowListFloat.h>
// End local includes
//

class ddbNode
{
    friend class odbNode;
public:
    ddbNode();
    ddbNode(
        const int index,
        const int _meshIndex,
        const int _userLabel,
        const float* _coord
    );

    inline int meshIndex() const { return m_meshIndex; };
    inline int meshNodeId() const { return index; };
    inline int nodeLabel() const { return userLabel; };
    inline cowListFloat coordinate() const { return cowListFloat(coord, 3); };

private:
    int index; // 0
    int m_meshIndex; // 4, 1
    int userLabel; // 8, 2
    float coord[3]; // 12
};

#endif // ddbNode_h