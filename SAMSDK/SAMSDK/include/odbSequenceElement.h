/* -*- mode: c++ -*- */
#ifndef odbSequenceElement_h
#define odbSequenceElement_h

// Begin local includes
#include <odbElement.h>
#include <odbMesh.h>
// End local includes

class odbSequenceElement
{
public:
    odbElement element(uint index) const;
    odbElement constGet(uint index) const;
    odbElement get(uint index);
    odbElement operator[](uint index) const;
    void append(const odbElement& element);
    void append(const odbSequenceElement& elementSequence);
    int size() const;
    bool isMember(const odbElement& element) const;
    bool isEqual(const odbSequenceElement& elementSequence) const;
    odbSequenceElement slice(const int& lo, const int& hi) const;

private:
    bool            m_allElements; // 0
    odbSequenceInt m_elIndexList; // 8
    odbMeshCOW        m_mesh; // 40

public:  // undocumented and unsupported
    odbSequenceElement();
    odbSequenceElement(const odbSequenceInt& elIndexList,
        const odbMeshCOW& mesh);
    odbSequenceElement(const odbMeshCOW& mesh);

    int numElements() const;
    odbElement anyElement(uint index) const; // includes internal elements

    QString instanceName() const;

    void SetList(const odbSequenceInt& list);
    void AppendLabel(int elementLabel);
    void AppendIndex(int elementIndex);

    odbElement ConstGet(uint index) const;
    odbElement Get(uint index);
    void Append(const odbElement& element);
    void Append(const odbSequenceElement& elementSequence);
    inline const odbMesh& mesh() const { return m_mesh.ConstGet(); };

    int Size() const;
};

inline bool operator==(
    const odbSequenceElement& a,
    const odbSequenceElement& b
)
{
    return a.isEqual(b);
}

inline bool operator!=(
    const odbSequenceElement& a,
    const odbSequenceElement& b
)
{
    return !(a.isEqual(b));
}

#endif // #ifndef odbSequenceElement_h
