#ifndef odbNode_h
#define odbNode_h

// Begin local includes
#include <odbTypes.h>


// Forward declarations
class ddbNode;

class odbNode
{
public:

    // documented and supported user interfaces

    // member access
    int label() const { return _userLabel; };
    odbSequenceFloat coordinate() const { return odbSequenceFloat(_coord, 3); };
    const float* coordinates() const { return _coord; };

    // comparison operator
    bool operator==(const odbNode& rhs) const { return !notEqual(rhs); };
    bool operator!=(const odbNode& rhs) const { return notEqual(rhs); };

    // undocumented and unsupported

    odbNode();
    odbNode(int index, int userLabel, int meshIndex, const float* coord);
    odbNode(const ddbNode& node);

    int index() const { return _index; };
    int meshIndex() const { return _meshIndex; };
    ddbNode node() const;
    bool notEqual(const odbNode& rhs) const;

private:
    int _index; // 0
    int _userLabel; // 4, 1
    int _meshIndex; // 8, 2
    float _coord[3]; // 12
};

#endif // odbNode_h