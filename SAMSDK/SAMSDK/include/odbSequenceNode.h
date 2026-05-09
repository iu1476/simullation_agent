/* -*- mode: c++ -*- */
#ifndef odbSequenceNode_h
#define odbSequenceNode_h

// Begin local includes
#include <odbNode.h>
#include <odbMesh.h>
// End local includes

class odbSequenceNode
{

public:  // documented and supported

    odbNode node(uint index) const;
    const odbNode constGet(const uint& index) const { return node(index); };
    odbNode get(const uint& index) { return node(index); };
    odbNode operator[](uint index) const;
    void append(const odbNode& node);
    void append(const odbSequenceNode& nodeSequence);
    int  size() const;
    bool isMember(const odbNode& node) const;
    bool isEqual(const odbSequenceNode& nodeSequence) const;
    odbSequenceNode slice(const int& lo, const int& hi) const;

    // undocumented and unsupported

    odbSequenceNode();
    odbSequenceNode(const odbSequenceInt& nodeIndexList,
        const odbMeshCOW& mesh);
    odbSequenceNode(const odbMeshCOW& mesh);

    int numNodes() const;

    QString instanceName() const;
    const odbNode ConstGet(const uint& index) const { return node(index); };
    odbNode Get(const uint& index) { return node(index); };
    void Append(const odbNode& node);
    void Append(const odbSequenceNode& nodeSequence);

    int Size() const;

    void SetList(const odbSequenceInt& list);
    void AppendLabel(int nodeLabel);
    void AppendIndex(int nodeIndex);
    const odbMesh& mesh() const { return m_mesh.ConstGet(); };

private:
    bool m_allNodes; // 0
    odbSequenceInt m_nIndexList; // 8
    odbMeshCOW m_mesh; // 40
};

inline bool operator==(
    const odbSequenceNode& a,
    const odbSequenceNode& b
)
{
    return a.isEqual(b);
}

inline bool operator!=(
    const odbSequenceNode& a,
    const odbSequenceNode& b
)
{
    return !(a.isEqual(b));
}

#endif // #ifndef odbSequenceNode_h