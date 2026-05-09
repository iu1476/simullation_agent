/* -*- mode: c++ -*- */
#ifndef dnsEdgeDensity_h
#define dnsEdgeDensity_h

// Begin local includes
#include <caxMeshPropData.h>
/* todo
#include <mutMesherTypes.h>
*/
#include <attAttrib.h>
#include <typTypeTag.h>
#include <cowListDouble.h>
#include <gmlCoedgeGI.h>

// forward declaration
class gmlVertexGI;
class gmlFaceGI;
class gmlCoedgeList;
class gslPoint;
class bgmAdaptiveSize;
class dnsAdaptiveEdgeSize;
class dnsDiscretizedCurve;

enum dnsSmoothSzJump_Type
{
    dns_SmoothSzJump_None = 0,
    dns_SmoothSzJump_Free,
    dns_SmoothSzJump_AF
};

struct dnsCurvatureLog
{
    int faceId;
    double averageK, biasRatio;
};


class dnsEdgeDensity : public attAttrib
{
public:
    // Constructors, Destructor


        // This constructor does the following:
        // * If an acis Seed Property is defined, 
        //   then create a wrapper around the acis prop.
        // * Otherwise, try DeriveFromOriginal
        // * Otherwise apply the default.
    dnsEdgeDensity(const gmlCoedgeGI*);

    // This constructor creates SYSTEM seeds by applying
    // target sizes specified at coedge vertices
    dnsEdgeDensity(
        const gmlCoedgeGI&,  // Coedge to which this density is applied 
        const gmlCoedgeGI&,  // Previous coedge in loop
        const gmlCoedgeGI&,  // Next coedge in loop
        double* targetSize = 0);  // array of vertex-based target sizes

        // Constructor for SYSTEM seeds
    dnsEdgeDensity(const gmlCoedgeGI*, int);

    // Used in Derive from original
    dnsEdgeDensity(const gmlCoedgeGI* child_coedge,
        const dnsEdgeDensity* original_density,
        bool derive_from_user_seeds = true);

    void ApplyToEdge();

    ~dnsEdgeDensity();

    // MEMBER FUNCTIONS

    void ResetUserDataFromCache();
    void SetFixedSystemData(const int num_elem, double*);
    void SetFinerSystemData(const int num_elem);
    void Debug() const;

    //
    //  Access methods
    //

    int  NumElem() const;

    double UserDefinedSize() const;
    double SizeAtEnd(const gmlVertexGI*) const;
    bool CurvatureBased() const;

    // Surface curvature compensation
    void CompIntProSeedsFromSurfCurvature(const gmlFaceGI*);
    double GetTransitionScaleFactor(const gmlFaceGI*) const;
    void ClearTransitionScaleFactor(const gmlFaceGI*);
    void ClearIntProSeeds();
    void InitUserSeedPosns();
    const double* GetUserSeedPosns();   // Caller does NOT own memory
    const double* GetUserSeedParams();  // Caller does NOT own memory
    bool ElemSzIncParam() const;
    caxSeedType    Type() const;
    caxSeedStatus  EDStatus() const;
    caxSeedCreator SeedCreator() const;
    caxSeedBiasMethod BiasMethod() const;
    double LFRatio() const;

    caxSeedControls& GetSeedControls() { return _seed_controls; };

    void SetSystemFixed(bool flag) { systemFixed = flag; }
    bool SystemFixed() const { return systemFixed; }
    void SetSystemAdjusted(bool adjusted, int face_index = 0) {
        if (adjusted)
            _adjust_face_index = face_index;
        else
            _adjust_face_index = -1;
    }
    bool SystemAdjusted(int& face_index) const {
        face_index = _adjust_face_index;
        if (_adjust_face_index >= 0)
            return true;
        return false;
    }

    // The END where the small elements are located.
    const gmlVertexGI* SelectedEndVertex() const;

    // This is the vertex where the first element is placed
    const gmlVertexGI& FirstElemVertex() const;

    // Get the vertex next to the smallest element
    const gmlVertexGI& VertexAdjSmallestElem() const;

    const gmlCoedgeGI* RefCoedge() const;

    void SetUserNumElem(int); // Set method

    double GetUserQd();

    double EdgeLength() const { return _edge_length; }

    ////////////////////////////////////////////////////////////
    //
    // THE FOLLOWING METHODS RELATE TO INTPRO SEEDS ONLY
    //
    //$
    void   InitIntproSeeds();  // Brings them into line with the user settings
//$
    int  IntproNumElem() const;
    //$
    double IntproDefinedSize() const;
    //$
    const double* GetIntproSeedPosns(dnsSmoothSzJump_Type smType = dns_SmoothSzJump_None);  // Caller does NOT own memory
//$
    const double* GetIntproSeedParams(); // Caller does NOT own memory
//$    
    bool InConflict() const;
    //$
    void SetIntproNumElem(const int); // Set method
//$
    void SetIntproSeedPosns(double*, int num_ip_elems);

    void SetIntproExplSeedPositions(double*, int num_ip_elems);
    //$
    void SetInConflict(bool);
    //$
    void ConvertIntproToUser(); // convert intpro seeds to system seeds
    void CopyIntproToUser();   // copy intpro seeds to user seeds for debugging
//$
    bool SurfCurvatureDrivenSizing() const {
        return (_surface_driven_sizing == 0 ? false : true);
    }
    //$
    void OverrideFixedStatus() {
        _seed_controls.SetSeedStatus(cax_SEEDFREE);
    }
    //$
    void EnforceSeedStatus(caxSeedStatus status)
    {
        if (_seed_status_enforced) return;
        _seed_status_cache = _seed_controls.GetSeedStatus();
        _seed_controls.SetSeedStatus(status);
        _seed_status_enforced = true;
    }
    //$
    void RestoreSeedStatus()
    {
        if (!_seed_status_enforced) return;
        _seed_controls.SetSeedStatus(_seed_status_cache);
        _seed_status_enforced = false;
    }

    double NumElemsParam(double);



    // ATTRIBUTE SUPPORT METHODS

    virtual void CopyTo(const gmlGeometricComponent*);   // Performs a deep copy, argument coedge must be
                                          //  the original_gc of the corr object calling


    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    // Adaptivity
    bool SetAdaptiveSeeds(bgmAdaptiveSize& sizer);

    // access to sizes of seed elements adjacent to start and end vertices
    double GetStartSeedSize() const { return _start_seed_size; };
    double GetEndSeedSize() const { return _end_seed_size; };
    void SetStartSeedSize(double size) { _start_seed_size = size; };
    void SetEndSeedSize(double size) { _end_seed_size = size; };
    void InitStartAndEndSeedSizes() { _start_seed_size = _end_seed_size = -1.0; };

    // access to target sizes at start and end vertices
    double GetStartTargetSize() const { return _start_target_size; };
    double GetEndTargetSize() const { return _end_target_size; };
    void SetStartTargetSize(double size) { _start_target_size = size; };
    void SetEndTargetSize(double size) { _end_target_size = size; };
    void InitStartAndEndTargetSizes() { _start_target_size = _end_target_size = -1.0; };

    // access to start and end vertices of the reference coedge
    const gmlVertexGI& StartVertex() const { return _ref_coedge->StartVertex(); };
    const gmlVertexGI& EndVertex() const { return _ref_coedge->EndVertex(); };

    // surface curvature cache control
    void EjectSurfaceCurvatureLog(int& numFaces, int& numFacesAllocated, dnsCurvatureLog*& curvatureLog);
    void InsertSurfaceCurvatureLog(int numFaces, int numFacesAllocated, dnsCurvatureLog* curvatureLog);

protected:


private:


    // private constructor - should not be used
    dnsEdgeDensity();

    // This constructor creates SYSTEM seeds by interpolating
    // the element size between the two gived coedges.
    void ApplyAverageSeedSize(const gmlCoedgeGI&, const gmlCoedgeGI&, const gmlCoedgeGI&);

    void InitializeBasicData();

    double* GetUserUniformPosns();
    double* GetSagSzBoundedPosns();
    double* GetSagSzBoundedPosnsViaMarch();
    void DecomposeCurveIntoSegments(cowListDouble& cumulative_seg_lengths,
        cowListDouble& segment_min_radii,
        cowListDouble& cusp_params,
        bool march_forward);

    double GetParamAtDistance(double ref_param, double step_size, bool march_forward) const;
    double GetRadiusOfCurvature(double param) const;

    double* GetUserBiasPosns();
    double* GetUserExplicitPosns();

    void SetIntproUniformPosns(dnsSmoothSzJump_Type smType = dns_SmoothSzJump_None);
    void SetIntproBiasPosns();
    void SetIntproExplPosns();
    void SetIntproSagSzBoundedPosns(dnsSmoothSzJump_Type smType = dns_SmoothSzJump_None);
    void SetIntproAdaptivePositions();

    double* CreateUniformParams(int) const;

    double* CreateBiasParams(int, double) const;
    double* CreateSingleBiasParams(int, double) const;
    double* CreateDoubleBiasParams(int, double) const;

    double* CreateExplicitParams(const cowListDouble& elem_lengths) const;

    void DeriveMyDataFromOriginal(const gmlCoedgeGI*,// Child coedge
        bool derive_from_user_seed);
    bool MyCoedIsNodeCoincident(dnsEdgeDensity* parent_density,
        bool wrt_user_seeds) const;

    void DeriveMyDnsFromUserNodes(dnsEdgeDensity* parent_density);

    void DeriveMyDnsFromIntproNodes(dnsEdgeDensity* parent_density);

    void DeriveApproxData(const gmlCoedgeGI*, dnsEdgeDensity*);

    void AttachAttribToOwner();

    void EvalUserQd();

    void EvalIntproQd();

    caxSeedControls GetDefaultControls() const;

    double GetLocalTol(const gmlCoedgeGI* ce) const;

    void LogFaceCurvature(const gmlFaceGI* f, double k1, double k2);

    bool GetFaceCurvature(const gmlFaceGI* f, double& k1, double& k2);

    double CompElemSzSurfCurv(double surf_rad) const;

    // Adaptivity
    bool SetAdaptiveSize(bgmAdaptiveSize& sizer);
    void FixAdaptiveSamplePointsAtCusps();

    // compute seed sizes adjacent to start and end vertices and store them
    void ComputeSeedSizesAtVertices();

    // smooth seed size jumps
    void SmoothSeedSizeJumps(cowListDouble& elem_lengths, dnsSmoothSzJump_Type smType);

    // if min and max sizes specified, convert them to number and ratio
    void ConvertBiasSizesToNumberAndLFRatio();
    void ConvertBiasSizesToNumberAndLFRatio_Single();
    void ConvertBiasSizesToNumberAndLFRatio_Double();
    void ConvertBiasSizesToNumberAndLFRatio_Double_Even(double&, int&, double, double);
    void ConvertBiasSizesToNumberAndLFRatio_Double_Odd(double&, int&, double, double);

    // Operators 

    bool operator==(const dnsEdgeDensity&) const;
    bool operator!=(const dnsEdgeDensity&) const;


    ////////////////////////////////////////////////
    // Class Data Members

    const gmlCoedgeGI* _ref_coedge;

    caxSeedControls    _seed_controls;

    // parametric position of nodes along coedge. It is being used with
    // explicit type of distribution
    double* _param_pos;

    // buffer containing the position of the nodes along the coedge.
    // the 1D array is organized as (x1,y1,z1), (x2,y2,z2),....
    double* _pos;

    // discrete curve representation used in curvature based seeding
    dnsDiscretizedCurve* _cd;

    double _user_qd;


    // THE FOLLOWING DATA IS SPECIFIC TO INTPRO SEEDS

    int   _num_intpro_elems;

    double* _intpro_seeds_pos;

    double* _intpro_seeds_params;

    double  _intpro_qd;

    double  _edge_length;

    // sizes of seed elements adjacent to start and end vertices
    double _start_seed_size, _end_seed_size;

    // target seed sizes at start and end vertices
    double _start_target_size, _end_target_size;

    dnsAdaptiveEdgeSize* _adaptiveSize;

    bool    _in_conflict;     // true if in conflict after intpro

    // data members that supports incremental meshing
    bool systemFixed;
    bool cacheDefined;
    int _adjust_face_index;
    caxSeedControls    _seed_controls_cache;

    // storage for previous seed status
    // it is used for recovering seed status after FIXED status was enforced for IntPro purposes
    caxSeedStatus _seed_status_cache;
    bool _seed_status_enforced;

    // surface curvature compensation scheme
    int _numFaces, _numFacesAllocated;
    dnsCurvatureLog* _curvatureLog;

    // surface curvature compensation type
    int _surface_driven_sizing;  // 0 -> N/A; 1 -> Uniform; 2 -> Bias

      // Max elem size that meets sag requirement (constant curvature only).
    double _sagBoundMaxSize;
};


// General support for the EdgeDensity attribute.


extern dnsEdgeDensity* dnsGetDensity(const gmlCoedgeGI*);

extern bool dnsGcHasSeedControls(const gmlGeometricComponent*);

extern bool dnsGcHasPartSeedProp(const gmlGeometricComponent*);

extern caxSeedControls dnsGetPartSeeds(const gmlGeometricModel*);

extern bool dnsIsElemSzIncWrtParam(const gmlCoedgeGI*, const gmlVertexGI*);

extern int dnsNumUserElemsInSide(gmlCoedgeList*);

extern int dnsNumIntproElemsInSide(gmlCoedgeList*);

extern void dnsSynchronizeSeeds(const gmlGeometricModel*);


#endif  // #ifdef dnsEdgeDensity_h