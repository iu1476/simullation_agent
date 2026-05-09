/* -*- mode: c++ -*- */
#ifndef mgnCElemTypeTypes_h
#define mgnCElemTypeTypes_h

//
// Includes
//

// Begin local includes

//
// Constants
//



//
// Class definition
//

typedef enum
{
    mgnC_NULL_Shape = 0,
    mgnC_PointShape = 1,
    mgnC_LineShape = 2,
    mgnC_TriShape = 3,
    mgnC_QuadShape = 4,
    mgnC_TetShape = 5,
    mgnC_WedgeShape = 6,
    mgnC_HexShape = 7
} mgnCShapeParam;

typedef enum
{
    mgnC_NULL_Space = 0,
    mgnC_0D_Space = 1,
    mgnC_1D_Space = 2,
    mgnC_2D_Space = 3,
    mgnC_3D_Space = 4

} mgnCSpaceParam;

typedef enum
{

    // 2D_Any_Idzn Incorporates all the 2D type idealizations
    // AXI_Gen incoprorates the two general AXI types AXI and AXI_T

    mgnC_NULL_Idzn = 0,
    mgnC_2D_GenIdzn = 1,
    mgnC_2D_PE_Idzn = 2,
    mgnC_2D_GPE_Idzn = 3,
    mgnC_2D_PS_Idzn = 4,
    mgnC_2D_Any_Idzn = 5,
    mgnC_AXI_Idzn = 6,
    mgnC_AXI_T_Idzn = 7,
    mgnC_AXI_Gen_Idzn = 8,
    mgnC_AXI_NAX_Idzn = 9,
    mgnC_3D_Idzn = 10

} mgnCIdealization;

typedef enum
{
    mgnC_NULL_Field = 0,
    mgnC_U_Field = 1,
    mgnC_T_Field = 2,
    mgnC_CFP_Field = 3,
    mgnC_UFP_Field = 4,
    mgnC_PP_Field = 5,
    mgnC_AP_Field = 6,
    mgnC_C_Field = 7,
    mgnC_E_Field = 8
} mgnCField;

class mgnCSolnField
{
public:
    mgnCSolnField(mgnCField var = mgnC_NULL_Field, mgnCField due_to = mgnC_NULL_Field)
    {
        _var = var; _due_to = due_to;
    };

    ~mgnCSolnField()
    { };

    mgnCField Var() const { return _var; }
    mgnCField DueTo() const { return _due_to; }

    // eg this_soln_field.Var = mgnC_U_Field
    //    this_soln_field.DueTo = mgnC_T_Field
    //    equivalent to this_soln_field.U_T

private:
    mgnCField _var;
    mgnCField _due_to;
};


typedef enum
{

    mgnC_NULL_Order = 0,
    mgnC_0_Order = 1,
    mgnC_1_Order = 2,
    mgnC_1N_Order = 3,
    mgnC_2_Order = 4,
    mgnC_2M_Order = 5,
    mgnC_2S_Order = 6,
    mgnC_2SN_Order = 7,
    mgnC_2L_Order = 8,
    mgnC_2V_Order = 9,
    mgnC_3_Order = 10,
    mgnC_2SIS_Order = 11 //improved surface stress formulation

} mgnCInterpOrder;


class mgnCSolnFieldOrder
{
public:

    mgnCSolnFieldOrder(mgnCInterpOrder prim_fo = mgnC_NULL_Order,
        mgnCInterpOrder sec_fo = mgnC_NULL_Order)
    {
        _prim_field_order = prim_fo; _sec_field_order = sec_fo;
    };
    ~mgnCSolnFieldOrder()
    { };

    mgnCInterpOrder PrimFO() const { return _prim_field_order; }
    mgnCInterpOrder SecFO() const { return _sec_field_order; }

private:
    mgnCInterpOrder _prim_field_order;
    mgnCInterpOrder _sec_field_order;
};


typedef enum
{
    mgnC_NULL_Integ = 0,
    mgnC_F_Integ = 1,
    mgnC_R_Integ = 2,
    mgnC_I_Integ = 3,
    mgnC_F_H_Integ = 4,
    mgnC_R_H_Integ = 5,
    mgnC_I_H_Integ = 6,
    mgnC_N_Integ = 7,
    mgnC_F_T_Integ = 8,
    mgnC_R_T_Integ = 9,
    mgnC_F_H_T_Integ = 10,
    mgnC_R_H_T_Integ = 11
} mgnCIntegMethod;



typedef enum
{
    mgnC_Unknown_Family = 0,  // Used for family conflict
    mgnC_NULL_Family,         // Used for undefined family
    mgnC_3DStress,
    mgnC_Acoustic,
    mgnC_AxiStress,
    mgnC_Beam,
    mgnC_BeamSection,
    mgnC_Cohesive,
    mgnC_ContinuumShell,
    mgnC_DiscRigid,
    mgnC_Elbow,
    mgnC_Gasket,
    mgnC_GPStrain,
    mgnC_HeatTransfer,
    mgnC_Membrane,
    mgnC_Piezo,
    mgnC_Pipe,
    mgnC_PStrain,
    mgnC_PStress,
    mgnC_Pore,
    mgnC_Shell,
    mgnC_Surface,
    mgnC_TCoupled,
    mgnC_TElectric,
    mgnC_Truss,
    mgnC_NonRigid,  // NonRigid encompasses all above except DiscRigid
    mgnC_Eulerian,
    mgnC_Cylindrical,
    mgnC_Fluid

    //   mgnC_Interaction, 
    //   mgnC_Connect, 
    //   mgnC_Infinite

} mgnCAnalysisFamily;


typedef enum
{
    mgnC_NULL_Elem_Lib = 0,
    mgnC_STD = 1,
    mgnC_EXP = 2,
    mgnC_STD_EXP = 3,
    mgnC_CFD = 4
} mgnCElemLibrary;




// The following types are only applicable to a small subset
// of element types. They allow us to characterise subtle
// differences between specific types of elements.


typedef enum
{
    mgnC_BeamTypeNA = 0,
    mgnC_ShearFlex = 1,
    mgnC_CubicFrmln = 2,
    mgnC_CubicInitSt = 3,
    mgnC_OpenSect = 4,
    mgnC_SF_OS = 5     // Shear Flexible, Open Section
} mgnCBeamType;

typedef enum
{
    mgnC_FrmlnTypeNA = 0,
    mgnC_COWFrmln = 1,   // Continuous Ovalization and Warping
    mgnC_DOFrmln = 2,    // Discontinuous Ovalization
    mgnC_DORFIFrmln = 3, // Discontinuous Ovalization, Reduced Fourier
    mgnC_ShellFrmln = 4,
    mgnC_MembFrmln = 5,
    mgnC_MembTwistFrmln = 6,
    mgnC_RigidLinkFrmln = 7,
    mgnC_RigidBeamFrmln = 8
} mgnCFrmlnType;

typedef enum
{
    mgnC_NumNodesNA = 0,
    mgnC_8Noded = 1,
    mgnC_9Noded = 2
} mgnCQuadNodeType;


typedef enum
{
    mgnC_StrnTypeNA = 0,
    mgnC_FiniteStrn = 1,
    mgnC_SmallStrn = 2,
    mgnC_SmallStrnWarp = 3
} mgnCShellStrnType;


typedef enum
{
    mgnC_NodalDofNA = 0,
    mgnC_5DofPerNode = 1,
    mgnC_6DofPerNode = 2
} mgnCShellDofPerNode;

typedef enum
{
    mgnC_HTTypeNA = 0,
    mgnC_ConvDiff = 1,
    mgnC_ConDiffDispCtrl = 2
} mgnCHeatTransType;



#endif  // #ifdef mgnC_ElemTypeTypes_h