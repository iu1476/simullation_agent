#ifndef ddbScopedNodeData_h
#define ddbScopedNodeData_h

// Begin local includes
#include <ddbNodeData.h>
#include <cowCOW.h>

// Forward declarations
class ddbPartInstance;

class ddbScopedNodeData : public ddbNodeData
{
public:
    ddbScopedNodeData(const odiKNodeDataShortcut& shortcut);
    ~ddbScopedNodeData();

    int getMeshNodeIndex(int userNodeLabel,
        const ddbPartInstance& instance) const;

    bool isNativeNode(int meshNodeIndex) const;

    int numNativeNodes() const;

    ddbPartInstance getPartInstance(int meshNodeIndex) const;

    bool appendScopedNode(
        int userNodeLabel,
        const ddbPartInstance& instance
    );

private:
};

COWCOW_DECL(ddbScopedNodeData);

#endif