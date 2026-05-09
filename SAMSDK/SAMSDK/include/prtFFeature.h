// prtFFeature.h
#ifndef prtFFeature_h
#define prtFFeature_h

// Begin local includes

#include <gmuFeature.h>
#include <gmlListComponent.h>
/*todo
#include <idb_Utils.h>
*/
#include <caxEnum.h>
#include <caxStruct.h>
#include <clsUid.h>


// End local includes

class brpEvaluatedGeom;

class gmlShellGeometry;
class gmlWireframe;
class depGraph;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;



// Some limit constants for geometry feature sizes.. Note that even though individual features
// may conform the aggregate should also conform( NYI). same as in prtK_PartProcedure 
static const double FEATURE_MAX_LENGTH = 1.0e5;
static const double FEATURE_MIN_DETAIL = 1.0e-5;


class prtFFeature : public gmuFeature 
{
public:
    // Constructors, destructor
    prtFFeature(uint instId, ftrFeatureList*);
    prtFFeature(const prtFFeature&);
    prtFFeature& operator=(const prtFFeature&);

    //Default constructor for restore.
    /* todo
    prtFFeature();
    */
    virtual void UpdateTimeStamps();

    virtual int GetEditedInstance(bool geometry_change) const;

    virtual QString GetDescription() const;
    virtual QString GetSpecDescription() const;

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();


    prtFFeature* DeepCopy() const
    {
        return (prtFFeature*)(this->gmuFeature::DeepCopy());
    }

    virtual bool RemoveAttachmentsFromGM();
    virtual bool AddSavedAttachmentsToGM();

    virtual bool RemoveWiresFromGM(gmlGeometricModel* gm);
    virtual bool AddSavedWiresToGM(gmlGeometricModel* gm);

    uint InstanceId() { return instId; }

protected:
    brpEvaluatedGeom* GetGeomData();

    caxBODY _gmAttachments;
    int _nRemovedAttachments;

    caxBODY _gmWireBody;
    int _nRemovedWires;

    bool Unite(caxBODY* caxBdyTool, // tool to add
        bool sanityChecks = true, bool keepBoundaries = false);
    bool Combine(caxBODY* caxBdyTool);  // body to combine, normally wire

    /// body will be added to existing gm without doing boolean and
    /// no intersecting boolean will be created
    bool CombineWithoutBoolean(caxBODY* caxBdyTool, bool updateFacets = true);
    bool AddAttachmentsToGM(caxBODY* addBody);

    bool Subtract(caxBODY* caxBdyTool, // cutting tool
        bool sanityChecks = true);
    bool GeneralBoolean(
        caxBoolOp, 
        caxBODY* caxBdyTool,
        bool sanityChecks = true, 
        bool keepBoundaries = false
    );

    bool PartHasVirtualTopology();

    void UpdatePartNativeMeshIds();

    //////////////////////////////////////////
    // Protected utility methods for use by subclasses.

    virtual void AddToGraph(depGraph&) const;

private:
    void Init();    // Called from each constructor.
    uint instId;

public:

    // Messaging/Database interface
    prtFFeature(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* prtFFeature.h */