#ifndef odpKVectorSet_h
#define odpKVectorSet_h

//
// Begin Local includes
//
#include <odpKDataSet.h>
#include <odmVectorSetRange.h>
#include <resFieldFrame.h>

//
// SECTION: Forward declarations
//
class odpKQuaternionSet;
class odmExtrapolateData;

//
// SECTION: Class definition
//
class odmVariable;
class g3dXForm;
class odmScalarSetRange;
class bmeFEMListSet;
class dtuDatumCsys;
class bmeMesh;

class odpKVectorSet : public odpKDataSet
{

public: // Exported methods

    /// Constructor
    odpKVectorSet(
        odmVectorSetType vType = odm_VECTORSET_DATASET,
        odmPositionEnm format = odm_NODAL,
        int size = 0,
        float initVal = shp_NotSuppliedReal32,
        resFieldCompletenessEnm completeness = res_FIELD_FULL,
        odmElementClassMap* emap = NULL
    );

    /// Construct a vector set from a quaternion set
    odpKVectorSet(const odpKQuaternionSet& quat);

    /// Copy constructor
    odpKVectorSet(const odpKVectorSet& copy);

    /// Set the value of a vector in the set
    void setVector(int index, const odmVector& v) 
    {
        float* ptr = getValPtr(index);
        if (ptr != NULL) {
            ptr[0] = v[0];
            ptr[1] = v[1];
            ptr[2] = v[2];
        }
    }

    /// Returns a unique nodal vector from the set
    bool getVector(int index, odmVector& vec) const {
        const float* ptr = getValuePtr(index);
        if (ptr) {
            vec[0] = ptr[0];
            vec[1] = ptr[1];
            vec[2] = ptr[2];
            return true;
        }
        vec[0] = m_initialValue;
        vec[1] = m_initialValue;
        vec[2] = m_initialValue;
        return false;
    }

    /// Populate a pre-allocated quternion array 
    void toQuatArray(const odmVector& scale, odiCQuaternion3dDataArray* quatArray) const;

    /// Return a quaterion
    void toQuat(int index, const odmVector& scale, odiCQuaternion3dDataArray& quat) const;

    void toQuat(int index, float* quat) const;

    /// Transform all vectors in the set
    void xform(const g3dXForm& xForm);

    /// Fancy trigonometric transform for cyclic symmetry
    void xform(float c, float s, const odpKVectorSet&);

    /// Rotate all vectors (suppress any translation)
    void rotate(const g3dXForm&);

    /// Returns the extruded bounding box of the all the vectors in the set
    void getExtrudedBounds(float extrudeDepth, float extrudeFraction, const g3dXForm& instXForm,
        odmVectorSetRange& bounds) const;

    /// Returns the swept bounding box of the all the vectors in the set
    void getSweptBounds(float startAngle, float endAngle, int numSegment, const g3dXForm& instXForm,
        odmVectorSetRange& bounds) const;

    /// Returns the data range of the magnitude of the vectors in the set
    bool getMagnitudeBounds(bmeFEMListSet* activeItems,
        odmScalarSetRange& bounds) const;

    void xformNodal(const odmVariable& variable, const odpKQuaternionSet*);
    void xformCsys(const odmFrame* frame, const odmVariable& var,
        const odiKElementClassListInElementDataShortcut* eClassListSC = NULL);
    void xformCsysClass(const odmFrame* frame, const odmVariable& var, int eClass);

    void xformRigid(const odmFrame* frame, const odmVariable& var,
        bool& hasDoneXform,
        double xform[3][3]);
    void xformRigid(const odmFrame* frame,
        const dtuDatumCsys* baseSys,
        const dtuDatumCsys* currSys,
        const odmVariable&,
        bool& hasDoneXform,
        double xform[3][3]);

    /// Make a copy of this dataset
    odmDataSet* deepCopy() const;

    void dump(const QString& lbl) const;
    float maximumMagnitude() const;

    bool isDeformation() const;

public: // Non-exported methods

    /// Destructor
    virtual ~odpKVectorSet();

    /// Set dataset from a resVectorFlt
    bool setData(const resFieldFrame& fieldFrame,
        const odmVariable& variable,
        const odmInstance& inst,
        int locIndex,
        const odiKElementClassShortcut eClassSC,
        int eClassIndex,
        bool extrapRequired,
        const bmeFEMElemList* elist);

    void setNodeVectorData(const odmVariable& variable,
        const resVectorFlt* resVec,
        const odmInstance& inst,
        const bmeFEMNodeList* nlist,
        odmVectorSetType vType = odm_VECTORSET_DATASET);

    void setElemVectorData(const odmVariable& variable,
        const resVectorFlt* resVec,
        const odmInstance& inst,
        const bmeFEMElemList* elist,
        int eClass = -1,
        odmVectorSetType vType = odm_VECTORSET_DATASET,
        bool extrapRequired = false);

    void setSurfaceData(const odmVariable& variable,
        const resVectorFlt* resVector,
        const odmInstance& inst,
        const bmeFEMElemList* elist,
        int eClass,
        const odiKElementClassShortcut eClassSC
    );

    void average(
        const odmVariable& variable,
        const odmInstance& inst,
        const bmeFEMElemList* excludedElems,
        const bmeFEMElemList* xfemElems,
        const odmDataSet* lsData,
        odmDataSet** outSet,
        bool
    );

    void computeComplexForm(const odmVariable& variable);

protected:
    void setDeformationData(const odmVariable& variable,
        const resVectorFlt* resVec,
        int num);

    void setFullVectorData(const odmVariable& variable,
        const resVectorFlt* resVec,
        int num,
        int eClass = -1,
        odmExtrapolateData* extrapData = NULL);

    void setPartialNodeVectorData(const odmVariable& variable,
        const resVectorFlt* resVec,
        const odmInstance& inst,
        int num,
        const bmeFEMNodeList* nList);

    void setPartialElemVectorData(const odmVariable& variable,
        const resVectorFlt* resVec,
        const odmInstance& inst,
        int num,
        const bmeFEMElemList& activeElements,
        int eClass = -1,
        odmExtrapolateData* extrapData = NULL);


    //Nodal data will do complex computation on read
    void setNodalComplexVectorData(const odmVariable& variable,
        const resVectorFlt*,
        const odmInstance& inst,
        int num);

    void computeInvariant(const odmVariable& variable,
        odmDataSet* outSet) const;

    void extractComponent(const odmVariable& variable,
        odmDataSet* outSet) const;

private:
    /// Assignment operator
    odpKVectorSet& operator=(const odpKVectorSet& rhs);

    void averageToNodes(
        const odmVariable& variable, 
        const odmInstance& inst,
        const odpKQuaternionSet* quatSet,
        const bmeFEMElemList* excludedElems,
        const bmeFEMElemList* xfemElems,
        const odpKScalarSet* lsData,
        odpKVectorSet** avgSet
    );

    void averageToNodalRegions(
        const odmVariable& variable,
        const odmInstance& inst,
        const odpKQuaternionSet* quatSet,
        const bmeFEMElemList* excludedElems,
        const bmeFEMElemList* xfemElems,
        const odpKScalarSet* lsData,
        odpKVectorSet** avgSet
    );
};

#endif // #ifndef odmVectorSet_h