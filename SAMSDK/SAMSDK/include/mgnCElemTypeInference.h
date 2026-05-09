/* -*- mode: c++ -*- */
#ifndef mgnCElemTypeInference_h
#define mgnCElemTypeInference_h

//
// Includes
//

// Begin local includes

#include <typTypeTag.h>
#include <omuObjVarray.h>
#include <cowListString.h>
#include <QString>
#include <cowListInt.h>
#include <cowMapString2Uint.h>
#include <mgnCElemTypeTypes.h>
#include <bdoTypes.h>


//
// Constants
//

//
// Class definition
//

class mgnCElemTypeParams
{

public:
    mgnCElemTypeParams(mgnCShapeParam,
        mgnCSpaceParam,
        mgnCIdealization,
        mgnCSolnField,
        mgnCInterpOrder,
        mgnCSolnFieldOrder,
        mgnCIntegMethod,
        QString,  // Element type string
        mgnCAnalysisFamily,
        QString, // Element description string
        mgnCElemLibrary); // STD or STD_EXP
    
    
    mgnCElemTypeParams(mgnCShapeParam,
        mgnCSpaceParam,
        mgnCIdealization,
        mgnCInterpOrder,
        QString,  // Element type string
        QString,  // Element description string
        mgnCElemLibrary,
        mgnCAnalysisFamily);


    ~mgnCElemTypeParams();


    // Member functions

    mgnCShapeParam      GetShapeParam() const { return _elem_shape; }
    mgnCSpaceParam      GetSpaceParam() const { return _geom_body_dim; }
    mgnCIdealization    GetIdealization() const { return _elem_idzn; }
    mgnCSolnField       GetSolnField() const { return _elem_s_field; }
    mgnCInterpOrder     GetInterpOrder() const { return _elem_geom_ord; }
    mgnCSolnFieldOrder  GetSolnFieldOrder() const { return _elem_sf_ord; }
    mgnCIntegMethod     GetIntegMethod() const { return _elem_int_mthd; }
    QString           GetV5ElemType() const { return _v5_elem_type; }
    mgnCAnalysisFamily  GetAnalysisFamily() const { return _analysis_family; }
    QString           GetV5ElemDesc() const { return _v5_elem_description; }
    mgnCElemLibrary     GetElemLibrary() const { return _element_library; }

    // Data enquiry routines

    bool ActiveParamsMatch(const mgnCElemTypeParams&) const;

    bool ElemPartStringMatch(const QString&) const;

protected:

private:

    mgnCShapeParam       _elem_shape; // 0
    mgnCSpaceParam       _geom_body_dim; // 4, 1
    mgnCIdealization     _elem_idzn; // 8, 2
    mgnCSolnField        _elem_s_field; // 12, 3; 16, 4
    mgnCInterpOrder      _elem_geom_ord; // 20, 5
    mgnCSolnFieldOrder   _elem_sf_ord; // 24, 6; 28, 7
    mgnCIntegMethod      _elem_int_mthd; // 32, 8
    QString            _v5_elem_type; // 40, 5
    mgnCAnalysisFamily   _analysis_family; // 56, 14
    QString            _v5_elem_description; // 64, 8 
    mgnCElemLibrary      _element_library; // 80, 20

};


class mgnCSpecificElemTypeParams
{

public:

    mgnCSpecificElemTypeParams(QString,
        mgnCBeamType,
        mgnCFrmlnType,
        mgnCQuadNodeType,
        mgnCShellStrnType,
        mgnCShellDofPerNode,
        mgnCHeatTransType);


    ~mgnCSpecificElemTypeParams();

    QString GetElemType() const { return _the_elem_type; }
    mgnCBeamType GetBeamType() const { return _beam_type; }
    mgnCFrmlnType GetFrmlnType() const { return _frmln_type; }
    mgnCQuadNodeType GetQuadNodeType() const { return _quad_node_type; }
    mgnCShellStrnType GetShellStrnType() const { return _shell_strn_type; }
    mgnCShellDofPerNode GetShellDofPerNode() const { return _num_dof_per_node; }
    mgnCHeatTransType GetHeatTransType() const { return _heat_trans_type; }


protected:

private:

    QString _the_elem_type;
    mgnCBeamType _beam_type;
    mgnCFrmlnType _frmln_type;
    mgnCQuadNodeType _quad_node_type;
    mgnCShellStrnType _shell_strn_type;
    mgnCShellDofPerNode _num_dof_per_node;
    mgnCHeatTransType _heat_trans_type;

};



// Instantiators for the typed versions of omuVarrayPtr
typedef omuObjVarray<mgnCElemTypeParams> mgnCElemTypeParamsList;
typedef omuObjVarray<mgnCSpecificElemTypeParams> mgnCSpecificParamsList;

class mgnCElemTypeInference
{

public:

    static void Initialize();

    static void Finalize();

    // Return the Singleton (see 'Design Patterns', Gamma et al., pg. 127ff)
    static const mgnCElemTypeInference* GetInstance();

    // Member functions

    const mgnCElemTypeParamsList* GetElemTypeParamList() const;


    // The supplied arguments came across from the job
    // on the job side they were derived from the part

    cowListString GetFamilyOptions(mgnCSpaceParam,
        mgnCIdealization,
        bool,              // is a dicsrete rigid surface
        bool,              // is an eulerian body
        mgnCElemLibrary   // Required library
    ) const;

    QString GetFamilyString(mgnCAnalysisFamily) const;
    mgnCAnalysisFamily GetFamilyEnum(QString family_string) const;


    void GetIdzAndFamily(
        const QString&, mgnCIdealization&, mgnCAnalysisFamily&) const;

    bool SupportsElem(const QString&) const;

    bool ElementInLibrary(const QString& elem,
        const mgnCElemLibrary& lib) const;

    // Return the family corresponding to the given element
    QString GetFamily(const QString&) const;  // given element 

    void GetShapeAndOrder(const QString&,      // given element
        mgnCShapeParam&,      // Returned shape
        mgnCInterpOrder&) const; // Returned order

    QString GetElementDescription(const QString&) const;     // given element

    mgnCElemLibrary GetElementLibrary(const QString&) const;

    QString GetDefaultElemType(mgnCInterpOrder,
        mgnCShapeParam,
        mgnCIdealization,  // Passed over in the step
        mgnCElemLibrary,
        bool is_disc_rigid,
        bool is_eulerian) const;              // Passed over in the step

    bool ElemIsAPreference(const QString&, const mgnCElemLibrary&) const;

    bool ExplicitElements(const cowListString&) const;

    // Returns a list of V5 element types which match the 
    // supplied (vague) pattern of characteristic parameters.
    // Also returns a textual description of those element types

    void GetElemTypeOptions(const mgnCElemTypeParams&,
        cowListString&
    ) const;


    // Gets the element type options for the supplied parameters
    // The first three arguments are attributes of the part and 
    // came over from the job, the remaining parameters were
    // selected by the user.

    void GetElemTypeOptions(mgnCSpaceParam,
        mgnCIdealization,
        mgnCShapeParam,                // required_shape
        mgnCInterpOrder,               // required_order
        mgnCAnalysisFamily,            // required_family
        mgnCElemLibrary,               // Required library STD or EXP
        cowListString&                 // elem_list returned
    ) const;

    bool PartTypeElemTypeCompatible(const QString& elemTypeLabel,
        const bdoAnalysis partType) const;

    // Queries to support gui toggles

    bool ElemIsHybrid(QString) const;
    bool ElemIsReduced(QString) const;
    bool ElemIsStdOnly(QString) const;
    bool ElemIsIncMode(QString) const;
    bool ElemIsModifiedSF(QString) const;
    bool ElemIsImprovedSurfStress(QString) const;
    bool ElemIsOpenSect(QString) const;
    bool ElemIsConvectDiff(QString) const;
    bool ElemIsDispCtrl(QString) const;
    bool ElemIsWarpedShell(QString) const;
    bool ElemIsTdboGasket(QString) const;
    bool ElemIsAxiTwist(QString) const;
    bool ElemHasGPE_Prefix(QString)const;
    bool ElemHasQuadInterpInRadialDir(QString) const;

    // Queries to support radio buttons.

    bool ElemIsCubicStraight(QString) const;
    bool ElemIsCubicBeam(QString) const;
    bool ElemIsShearFlexBeam(QString) const;
    bool ElemIsPlaneStress(QString) const;
    bool ElemIsPlaneStrain(QString) const;
    bool ElemIsGenPlaneStrain(QString) const;

    bool ElemIsPlaneStressIdealization(QString) const;
    bool ElemIsPlaneStrainIdealization(QString) const;
    bool ElemIsGenPlaneStrainIdealization(QString) const;

    bool ElemIsElbowCOW(QString) const;   // Continuous Ovalization and Warping
    bool ElemIsElbowDO(QString) const;    // Discontinuous Ovalization
    bool ElemIsElbowDORFI(QString) const; // Discontinuous Ovalization, Reduced Fourier Interpolation.
    bool ElemIsRigidBeam(QString) const;
    bool ElemIsRigidLink(QString) const;
    bool ElemIs9NodedQuad(QString) const;
    bool ElemIsFiniteStrain(QString) const;
    bool ElemIsSmallStrain(QString) const;
    bool ElemHas5DofPerNode(QString) const;
    bool ElemHas6DofPerNode(QString) const;
    bool ElemIsInfiniteAcoustic(QString) const;
    bool ElemIsInterfaceAcoustic(QString) const;
    bool ElemIsShell(QString) const;
    bool ElemIsMembrane(QString) const;
    bool ElemIsCohesive(QString) const;
    bool ElemIsContinuumShell(QString) const;
    bool ElemIsCylindrical(QString) const;
    bool ElemIs3DStress(const QString&) const;
    bool ElemIsEulerian(QString) const;

    bool ElemIsMembraneTwist(QString) const;
    bool ElemNeedsMembraneBtn(QString) const;
    bool ElemNeedsShellBtn(QString) const;

    bool HybridElemOnList(cowListString) const;
    bool ReducedIntToggleRequired(cowListString) const;
    bool IncModeElemOnList(cowListString) const;
    bool ModifiedSFElemOnList(cowListString) const;
    bool ModifiedToggleRequired(cowListString) const;
    bool SurfStressToggleRequired(cowListString) const;
    bool OpenSectTypeOnList(cowListString) const;
    bool ConvectDiffTypeOnList(cowListString) const;
    bool DispCtrlTypeOnList(cowListString) const;
    bool WarpedShellTypeOnList(cowListString) const;

    bool DisplacementHrglsSFToggle(const cowListString&) const;
    bool RotHrglsSFToggle(const cowListString&) const;
    bool OutOfPlaneHrglsSFToggle(const cowListString&) const;
    bool LinBulkViskSFToggle(const cowListString&) const;
    bool QuadBulkViskSFToggle(const cowListString&) const;

    // Returns TRUE if the respective RadioPanels
    // should be used to provide filters for the
    // given list.
    bool Beam2RadioPanel(cowListString) const;
    bool Beam3RadioPanel(cowListString) const;
    bool AnalysisRadioPanel(cowListString, cowListInt&) const;
    bool FrmlElbowRadioPanel(cowListString) const;
    bool FrmlAxiRadioPanel(cowListString) const;
    bool FrmlRigidRadioPanel(cowListString) const;
    bool StrainRadioPanel(cowListString) const;
    bool Strain3RadioPanel(cowListString) const;
    bool DofRadioPanel(cowListString) const;
    bool NumNodesRadioPanel(cowListString) const;
    bool NumFModesRadioPanel(cowListString) const;
    bool KinSpltRadioPanel(cowListString) const;
    bool SO_AccuracyRadio(cowListString) const;
    bool DistortionCtrlRadio(cowListString) const;
    bool ExplHrgls3RadioPanel(cowListString) const;
    bool ExplHrgls5RadioPanel(cowListString) const;
    bool StdOnlyHrglsRadioPanelElems(cowListString) const;

    bool StdHrglsRadioPanel(cowListString) const;
    bool MembHrglsRadioPanel(cowListString) const;
    bool BendHrglsRadioPanel(cowListString) const;
    bool DrillHrglsRadioPanel(cowListString) const;
    bool AcousticRadioPanel(cowListString) const;
    bool ViscosityRadioPanel(cowListString) const;
    bool ElemDeletionRadioPanel(cowListString) const;
    bool MaxDegradationRadioPanel(cowListString) const;

    // Returns a list of V5 element types whose type string
    // is a superset of the supplied string. eg if the supplied 
    // is 'CP' then all the CPE and CPS elements will be returned 
    // Uses the ANSI strstr()

    cowListString GetAbqElemTypes(const QString&) const;


    // Data enquiry routines


private:

    // Called only in Initialize()
    mgnCElemTypeInference();

    // Called only in Finalize()
    ~mgnCElemTypeInference();

    void BuildFamilyStrings();

    void GetIdzAndFamily_UnsupportedTypes(const QString&,
        mgnCIdealization&,
        mgnCAnalysisFamily&) const;

    void GenerateInferenceTable01();
    void GenerateInferenceTable02();
    void GenerateInferenceTable03();
    void GenerateInferenceTable04();
    void GenerateInferenceTable05();
    void GenerateInferenceTable06();
    void GenerateInferenceTable07();
    void GenerateInferenceTable08();
    void GenerateInferenceTable09();
    void GenerateInferenceTable10();
    void GenerateInferenceTable11();
    void GenerateInferenceTable12();
    void GenerateInferenceTable13();
    void GenerateInferenceTable14();
    void GenerateInferenceTable15();
    void GenerateInferenceTable16();
    void GenerateInferenceTable17();
    void GenerateInferenceTable18();
    void GenerateInferenceTable19();
    void GenerateInferenceTable20();
    void GenerateInferenceTable21();
    void GenerateInferenceTable22();
    void GenerateInferenceTable23();
    void GenerateInferenceTable24();
    void GenerateInferenceTable25();
    void GenerateInferenceTable26();
    void GenerateTableOfUnsupportedTypes();

    void CheckElemCoverage();

    void GenerateSubTable();

    void SetElemPreferences();

    bool IsReducedIntegration(mgnCIntegMethod) const;

    static mgnCElemTypeInference* _instance;

    mgnCElemTypeParamsList _element_table;

    mgnCElemTypeParamsList _unsupported_element_table;

    mgnCSpecificParamsList _element_sub_table;

    cowListString _preference_list;

    // Map for quickly finding an element in the table
    cowMapString2Uint _elemTableMap;

    const mgnCElemTypeParams* FindElement(const QString& elem) const;
    bool IsExplicitElem(const mgnCElemTypeParams&) const;

    // Element Family names retrieved from mgnCLabelMap
    QString
        _str_3DStress,
        _str_Acoustic,
        _str_AxiStress,
        _str_Beam,
        _str_BeamSection,
        _str_Cohesive,
        _str_ContinuumShell,
        _str_Cylindrical,
        _str_DiscRigid,
        _str_Elbow,
        _str_Gasket,
        _str_GenPlnStrn,
        _str_HeatTrnsfr,
        _str_Membrane,
        _str_Piezoelec,
        _str_Pipe,
        _str_PlnStrain,
        _str_PlnStress,
        _str_PFluidStr,
        _str_Surface,
        _str_Shell,
        _str_ThermCpled,
        _str_ThermElec,
        _str_Truss,
        _str_Eulerian,
        _str_Fluid;

    //   void RemoveDuplicates(cowListString);

    cowListString SortFamilyList(const cowListString&) const;

};

// extern mgnCElemTypeParams
// mgnCGetElemTypeParms(const gml_GeometricComponent*, 
//		      mgnCSolnFieldOrder);

#endif  // #ifdef mgnCElemTypeInference_h