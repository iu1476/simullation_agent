/* -*- mode: c++ -*- */
#ifndef odbMeshList_h
#define odbMeshList_h

// Begin local includes
#include <odbMesh.h>
#include <cowList.h>
// End local includes

COWLIST_DECL(odbMeshCOW, SequenceMesh);

class odbMeshList
{
public:   // undocumented and unsupported
    odbMeshList();
    odbMeshList(const odbMeshCOW&);
    odbMeshList(const SequenceMesh&);

    void Append(const odbMeshCOW& m);
    void Append(odbMeshList& ml);
    void Insert(const odbMeshCOW& m);
    void Insert(odbMeshList& ml);

    int numMeshes() const { return m_meshSeq.Length(); }
    const odbMeshCOW mesh(int i) const;
    odbMeshCOW mesh(const QString& name) const;
    odbMeshCOW meshFromMeshIndex(int meshIndex) const;
    QString nameFromMeshIndex(int meshIndex) const;
    odbSequenceString instanceNames() const;

    bool IsSetNameTaken(const QString& name) const;

    bool IsMember(const QString& name) const;
    bool IsMember(const odbMesh& mesh) const;

    void ElIndexForIntEl(int partIndex,
        int classIndex, int intElNo,
        int& elClassIndex,
        int& elIndexInClass,
        int& elIndexInMesh);

    odbSequenceInt ConnIndicesForEl(
        int partIndex,
        int classIndex,
        int intElMeshIndex
    );

private:
    SequenceMesh m_meshSeq;
};

#endif // #ifndef odbMeshList_h