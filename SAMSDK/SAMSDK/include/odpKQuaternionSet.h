#ifndef odpKQuaternionSet_h
#define odpKQuaternionSet_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odpKDataSet.h>
#include <resFieldFrame.h>

//
// SECTION: Forward declarations
//
class odmVariable;
class odmExtrapolateData;
class odpKVectorSet;
class odpKTensorSet;
//
// SECTION: Class definition
//


/**
 *  Quaternion data set.
 */

class odpKQuaternionSet : public odpKDataSet
{

public: // Exported methods
    /// Constructor
    odpKQuaternionSet(
        odmPositionEnm format = odm_NODAL,
        int size = 0,
        float initVal = shp_NotSuppliedReal32,
        resFieldCompletenessEnm completeness = res_FIELD_FULL,
        odmElementClassMap* emp = NULL
    );

    /// Returns a quaternion from the set
    bool getQuaternion(int index, odmQuaternion& q) const 
    {
        const float* ptr = getValuePtr(index);
        if (ptr) 
        {
            q[0] = ptr[0];
            q[1] = ptr[1];
            q[2] = ptr[2];
            q[3] = ptr[3];
            return true;
        }
        q[0] = m_initialValue;
        q[1] = m_initialValue;
        q[2] = m_initialValue;
        q[3] = m_initialValue;
        return false;
    }

    void xformCsys(const odmFrame* frame, const odmVariable& var,
        const odiKElementClassListInElementDataShortcut* eClassListSC = NULL) {}
    void xformCsysClass(const odmFrame* frame, const odmVariable& var, int eClass) {}

    bool isOverridenByProjectedSystem() const { return m_projectedSystemOverride; }
    void setProjectedSystemOverride(bool val) { m_projectedSystemOverride = val; }
    void invert(int eClassIndex = -1);

    /// Returns a copy of this dataset
    odmDataSet* deepCopy() const;

    virtual odmDataSet& operator*=(const odmDataSet& rhs);
    virtual odmDataSet& operator/=(const odmDataSet& rhs);

public: // Non-exported methods

    /// Construct a quaternion set from a vector set
    odpKQuaternionSet(const odpKVectorSet& vecSet);

    /// Construct a quaternion set from a tensor set
    odpKQuaternionSet(const odpKTensorSet& tensorSet);

    /// Destructor
    virtual ~odpKQuaternionSet();

    /// Set the quaternion set
    void setQuaternionData(const odmVariable& variable,
        const resQuaternionFlt* resQuat,
        const odmInstance& inst,
        const bmeFEMElemList* elist,
        int eClass = -1,
        bool extrapRequired = false);


    /// Initialize quaternion to a constant value
    void initQuaternionData(const odmQuaternion& quat, int eClass = -1);

    /// Set the value of a quaternion in the set
    void setQuaternion(int index, const odmQuaternion& q) {
        float* ptr = getValPtr(index);
        if (ptr != NULL) {
            ptr[0] = q[0];
            ptr[1] = q[1];
            ptr[2] = q[2];
            ptr[3] = q[3];
        }
    }

    /// Populate dataset
    bool setData(const resFieldFrame& fieldFrame,
        const odmVariable& variable,
        const odmInstance& inst,
        int locIndex,
        const odiKElementClassShortcut eClassSC,
        int eClassIndex,
        bool extrapRequired,
        const bmeFEMElemList* elist);

    void toVector(int index, float* vec) const;


    void dump(const QString& lbl) const;

    void average(const odmVariable& variable,
        const odmInstance& inst,
        const bmeFEMElemList* excludedElems,
        const bmeFEMElemList* xfemElems,
        const odmDataSet* lsData,
        odmDataSet** outSet,
        bool);

protected:
    void setNodalQuaternionData(const odmVariable& variable,
        const resQuaternionFlt* resVec,
        int num,
        resFieldCompletenessEnm completeness);

    void setFullQuaternionData(const odmVariable& variable,
        const resQuaternionFlt* resVec,
        int num,
        int eClass = -1,
        odmExtrapolateData* extrapData = NULL);

    //loads ELEMENT_NODAL data (first node) as CENTROID
    void setConnectorQuaternionData(const odmVariable& variable,
        const resQuaternionFlt* resVec,
        const odmInstance& inst,
        int num,
        const bmeFEMElemList& activeElements,
        int eClass,
        odmExtrapolateData* extrapData = NULL);

    void setPartialQuaternionData(const odmVariable& variable,
        const resQuaternionFlt* resVec,
        const odmInstance& inst,
        int num,
        const bmeFEMElemList& activeElements,
        int eClass = -1,
        odmExtrapolateData* extrapData = NULL);

    void setMembers(const odmDataSet& dataSet);

private:

    void averageToNodes(const odmVariable& variable,
        const bmeFEMElemList* excludedElems,
        const odmInstance& inst,
        odpKQuaternionSet** avgSet);

    void averageToNodalRegions(const odmVariable& variable,
        const bmeFEMElemList* excludedElems,
        const odmInstance& inst,
        odpKQuaternionSet** avgSet);

    /// Copy constructor
    odpKQuaternionSet(const odpKQuaternionSet& copy);

    /// Assignment operator (unimplemented)
    odpKQuaternionSet& operator=(const odpKQuaternionSet& rhs);

private:
    bool m_projectedSystemOverride; // 400
};


#endif // #ifndef odpKQuaternionSet_h