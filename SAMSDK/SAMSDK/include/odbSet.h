#ifndef odbSet_h
#define odbSet_h

// Begin local includes
#include <odbEnum.h>
#include <odbSequenceNode.h>
#include <odbSequenceElement.h>
#include <odbSequenceSequenceElement.h>
#include <odbSequenceSequenceNode.h>
#include <odbMeshList.h>

#include <odiCEnums.h>
// End local includes


// Forward Declarations
class ddbSet;
COWCOW_DECL(ddbSet);
class rgnCSubsetData;

class odbSet
{
public:
    // member access
    QString name() const;
    bool isInternal() const;
    int size() const;
    odbEnum::odbSetTypeEnum type() const;
    odbSequenceString instanceNames() const;
    // data for instance sets
    odbEnum::odbElementFaceEnum face(int index);
    const odbSequenceNode& nodes() const;
    const odbSequenceElement& elements() const;
    const odbSequenceElementFace& faces() const;

    // data for assembly sets
    const odbSequenceNode& nodes(const QString& instanceName) const;
    const odbSequenceElement& elements(const QString& instanceName) const;
    const odbSequenceElementFace& faces(const QString& instanceName) const;

private:

    ddbSetCOW   m_set; // 0
    bool m_init; // 16
    bool m_isAssemblySet; // 17
    bool m_isRigidBodySet; // 18 reference_node_set for a rigid body
    QString m_name; // 24
    odbMeshList m_meshList; // 40
    odbSequenceSequenceElement m_elCon; // 72
    odbSequenceSequenceNode m_nCon; // 104
    odbSequenceSequenceElementFace m_faces; // 136

    void Init();
    void ReadNodes();
    void ReadElements();
    void ReadFaces();

    odbSequenceInt SetIndicesFromSubSetIndices(const rgnCSubsetData& subset) const;


public: // undocumented and unsupported
    odbSet();
    odbSet(const QString& name,
        const ddbSet& set,
        const odbMeshCOW& m,
        bool isRigidBodySet = false);
    odbSet(const QString& name,
        const ddbSet& set,
        const odbMeshList& ml,
        bool isRigidBodySet = false);

    ddbSet set() const;
    const odbMeshList& MeshList() const;

    bool isAssemblySet() const { return m_isAssemblySet; }
    bool isRigidBodySet() const { return m_isRigidBodySet; }
    bool isUnsorted() const;

    void summaryValue1(QString&) const {};
    void summaryValue2(QString&) const {};

    // utility
    odbSequenceInt SubsetUserLabels(int subsetIndex) const;
    void refreshMeshObject() const;

    void addLabels(const odbSequenceInt& labels,
        bool internal = false,
        bool unsorted = false);
    void addSurfaceLabels(const odbSequenceInt& labels,
        const odbSequenceElementFace faces,
        bool internal = false);
    void resetItemInit();
};

#endif // odbSet_h