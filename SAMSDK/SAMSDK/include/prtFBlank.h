/* -*- mode: c++ -*- */
#ifndef prtFBlank_h
#define prtFBlank_h

// Begin local includes
#include <caxEnum.h>
#include <caxStruct.h>
#include <ftrAccessor.h>
/* todo
#include <idb_Utils.h>
*/
#include <prtFFeature.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <omiIntTablePtr.h>
#include <gslBBox.h>
#include <gslPlane.h>
// End local includes

class brpEvaluatedGeom;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class gmlGeometricModel;

class prtFBlank : public prtFFeature
{
public:
    /////////////////////////////
    // Constructors, Destructor       

    prtFBlank(ftrFeatureList* fl,
        const caxBODY& caxbody,
        uint pagenum,
        double scale,
        caxGMType shapeState = cax_SOLID_GM);


    prtFBlank(const prtFBlank&);
    virtual ~prtFBlank();

    /////////////////////////////
    // Operators 

    prtFBlank& operator=(const prtFBlank&);
    bool operator==(const prtFBlank&) const;
    bool operator!=(const prtFBlank&) const;

    /////////////////////////////
    // Standard Feature members

    /// scale, then mirror about plane
    bool ScaleAndMirror(double scale,
        gslPlane plane,
        bool doMirror);

    bool Regenerate(ftrFeatureList*);
    bool Heal(uint steps, caxGMType shapeState = cax_SOLID_GM, double stitchTol = -1.0);
    bool RemoveInvalidGeometry();
    bool RemovePeriodicEdges();

    caxBODY GetAcisBody() { return _caxbody; }
    void SetAcisBody(caxBODY* in);

    caxGMType GetShapeState() const { return _shapeState; }

    virtual bool OK() const { return _ok; }
    virtual QString GetDescription() const;
    virtual QString GetSpecDescription() const;

    ///
    // Gets the persistent id counters.
    //
    // iCell   - out - Cell counter.
    // iFace   - out - Face counter.
    // iCoedge - out - Coedge counter.
    // iVertex - out - Vertex counter.
    //
    void GetPersIdCounters(int& iCell,
        int& iFace,
        int& iCoedge,
        int& iVertex) const
    {
        iCell = _last_cell_id_added;
        iFace = _last_face_id_added;
        iCoedge = _last_coedge_id_added;
        iVertex = _last_vertex_id_added;

    } // GetPersIdCounters

    ///
    // Sets the persistent id counters.
    //
    // iCell   - in - Cell counter.
    // iFace   - in - Face counter.
    // iCoedge - in - Coedge counter.
    // iVertex - in - Vertex counter.
    //
    void SetPersIdCounters(int& iCell,
        int& iFace,
        int& iCoedge,
        int& iVertex)
    {
        _last_cell_id_added = iCell;
        _last_face_id_added = iFace;
        _last_coedge_id_added = iCoedge;
        _last_vertex_id_added = iVertex;

    } // SetPersIdCounters

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    /////////////////////////////
    // Messaging/database interface


    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    prtFBlank* DeepCopy() const
    {
        return 0;
        /* todo
        return (prtFBlank*)(this->ftrFeature::DeepCopy());
        */
    }


    /// returns true if valid
    bool CheckValidity(bool mark, ///< if invalid entities should be marked
        bool tolerizeEnts = false); ///< Tolerize invalid entities

// Fixes normals of shell faces for 2D and Axisymmetric space
    void FixNormals();

    virtual void MinimizeMemory();

    int HealSteps() const { return _healSteps; }

protected:



    brpEvaluatedGeom* GetGMGeomData();
    caxGMType         _shapeState;
    bool               _ok;
    caxBODY   _caxbody;
    bool _good_body;
    bool  _originally_good_body;
    caxBodyPrecision _tolerant;
    int _last_face_id_added;
    int _last_coedge_id_added;
    int _last_vertex_id_added;
    int _last_cell_id_added;
    int _healSteps;

    int _granularity; //not saved to database

    omiIntTablePtr _faceDisplaymeshes;
    omiIntTablePtr _coedgeDisplaymeshes;
    omiIntTablePtr _vertexDisplaymeshes;

public:

    // Messaging/Database interface
    prtFBlank(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    void ClearDisplayMeshes(omiIntTablePtr& displaymeshes);
    void SetDisplayMeshOnFaces(gmlGeometricModel* gm);
    void PopulateCaxDisplayMeshes(const gmlGeometricModel* gm);

    clsUid m_ClsUid;
    clsUid m_BodyBlobClsUid;
};



typedef ftrAccessor<prtFBlank>prtFBlankAC;

#endif  // #ifdef prtFBlank_h