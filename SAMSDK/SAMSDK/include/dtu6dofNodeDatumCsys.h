/* -*- mode: c++ -*- */
#ifndef dtu6dofNodeDatumCsys_h
#define dtu6dofNodeDatumCsys_h
//
// Moving coordinate system following a 6-dof reference node
//
class aioostream;

// Begin local includes
#include <dtuDatumCsys.h>
#include <gslDot.h>

struct dtu6dofNodeCoord
{
    g3dVector position;
    float quaternion[4];

    dtu6dofNodeCoord() {
        quaternion[0] = quaternion[1] = quaternion[2] = 0.0;
        quaternion[3] = 1.0;
    }
};

class dtu6dofNodeDatumCsys : public dtuDatumCsys
{
public:
    dtu6dofNodeDatumCsys(uint,  // Datum feat ID
        bdoId inst_feat_id,
        int instanceID,
        int nodeLabel,
        dtuDatumCsysType,
        const dtuDatumCsys* initialOrientation = 0);

    virtual dtuDatumCsys* GetDisplayCoordSystem() const;
    virtual void DisplayGeometry(gslPoint&,
        gslVector&,
        gslVector&,
        gslVector&) const;
    virtual void Print(aioostream&) const;
    void Regenerate(const dtu6dofNodeCoord&,
        bool forDisplaySystem = false);
    int ConstInstanceID() const {
        return node.GetParentInstId();
    }
    int ConstNodeLabel() const {
        return node.GetEntityId();
    }
    void SetInitialXform(const gslMatrix& mat)
    {
        initial_transform = mat;
    }
    QString GetNodeInfo() const;
    virtual void Copy(dtuDatum*&, int id) const;
    virtual dtuDatum* Copy() const;
    virtual typTypeTag DynTypeId() const;
    static  typTypeTag TypeId();

    // Database interface
    dtu6dofNodeDatumCsys(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    gslDot node;
    clsUid m_ClsUid;
    // The following is based on exaggerated deformed coordinates
    // (displacement magnification factor != 1), for display purpose.
    // The one in base class dtuDatumCsys is based on true deformed
    // coordinates, for tensor transformation purpose.
    gslPoint d_origin;

    // The connectors project requires a more refined system where
    // the axes do not line up with the global ones initially. 
    gslMatrix initial_transform;
};

#endif