/* -*- mode: c++ -*- */
#ifndef mgnGMeshGuiDataBucket_h
#define mgnGMeshGuiDataBucket_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//
// Begin local includes
#include <qglobal.h>
//
// Constants
//

//
// Class definition
//


class mgnGMeshGuiDataBucket
{
public:
    // Constructors, Destructor

    mgnGMeshGuiDataBucket(
        const qint8 edge_density_method = 1,
        const qint8 edge_ensity_status = 1,
        const qint8 ed_seeds_by_size = 0,
        const double edge_density_len_ratio = 1.0,
        const bool mesh_seeds_display = false,
        const bool mesh_smooth_on = true,
        const int mesh_smooth_iterations = 5,
        const double mesh_smooth_tol_factor = 0.1,
        const bool in_create_seeds_mode = false);

    ~mgnGMeshGuiDataBucket();

    // set and access method
    void SetEdgeDensityMethod(const qint8);
    void SetEdgeDensityStatus(const qint8);
    void SetEdSeedsBySize(const qint8);
    void SetEdgeDensityLenRatio(const double);
    void SetMeshSeedsDisplay(const bool);
    void SetMeshSmoothOn(const bool);
    void SetMeshSmoothIterations(const int);
    void SetMeshSmoothTolFactor(const double);
    void SetInCreateSeedsMode(const bool);

    qint8 EdgeDensityMethod() const;
    qint8 EdgeDensityStatus() const;
    qint8 EdSeedsBySize() const;
    double EdgeDensityLenRatio() const;
    bool MeshSeedsDisplay() const;
    bool MeshSmoothOn() const;
    int MeshSmoothIterations() const;
    double MeshSmoothTolFactor() const;
    bool InCreateSeedsMode() const;

protected:

private:



    // integer code indicating the default method for distributing nodes
    // along edges.
    // edgeDensityMethod = 1 -> Uniform seeding - The Default
    // edgeDensityMethod = 2 -> Algebraic seeding
    // edgeDensityMethod = 3 -> Geometric seeding

    qint8 edgeDensityMethod; // 0, 0


    // flag for allowing variation of the nodes along edges to achieve
    // compatibility
    // edgeDensityStatus = 0 -> Floor Bounded 
    // edgeDensityStatus = 1 -> Free Seeding 
    // edgeDensityStatus = 2 -> Fixed Seeding 

    qint8 edgeDensityStatus; // 1, 1

    // flag used to determine if the seeds are assigned to edge
    // on the basis of element size or element number.

    qint8 edSeedsBySize; // 2, 1


    // integer code indicating the default type for selecting region
    // along edges.
    // Methods that are affected by this default are:
    // create mapping of geometric components into mesh regions.
    // msh_Mesh a geometric component or a geometric model.
    // split a geometric component or a complete geometric model.
    // region_selector_type = 1 Edges are selected  - The default
    // region_selector_type = 2 Faces are selected 
    // region_selector_type = 3 Cells are selected 

    qint8 entitySelectorType; // 3, 1

    // length ratio for edge density and display flag of mesh seeds

    double edgeDensityLenRatio; // 8, 1
    bool meshSeedsDisplay; // 16, 16

    // parameters for automatic mesh smoothing

    bool meshSmoothOn; // 17, 17
    int meshSmoothIterations; // 20, 5
    double meshSmoothTolFactor; // 24, 3

    // flag indicating CreateMeshSeeds mode state

    bool inCreateSeedsMode; // 32, 32

    // Operators - not implemented

    mgnGMeshGuiDataBucket& operator=(const mgnGMeshGuiDataBucket&);
    bool operator==(const mgnGMeshGuiDataBucket&) const;
    bool operator!=(const mgnGMeshGuiDataBucket&) const;

    mgnGMeshGuiDataBucket(const mgnGMeshGuiDataBucket&);

};

//
// Inline methods
//

inline qint8 mgnGMeshGuiDataBucket::EdgeDensityMethod() const
{
    return (edgeDensityMethod);
}

inline qint8 mgnGMeshGuiDataBucket::EdgeDensityStatus() const
{
    return (edgeDensityStatus);
}

inline qint8 mgnGMeshGuiDataBucket::EdSeedsBySize() const
{
    return (edSeedsBySize);
}

inline double mgnGMeshGuiDataBucket::EdgeDensityLenRatio() const
{
    return (edgeDensityLenRatio);
}

inline bool mgnGMeshGuiDataBucket::MeshSeedsDisplay() const
{
    return (meshSeedsDisplay);
}

inline bool mgnGMeshGuiDataBucket::MeshSmoothOn() const
{
    return (meshSmoothOn);
}

inline int mgnGMeshGuiDataBucket::MeshSmoothIterations() const
{
    return (meshSmoothIterations);
}

inline double mgnGMeshGuiDataBucket::MeshSmoothTolFactor() const
{
    return (meshSmoothTolFactor);
}

inline bool mgnGMeshGuiDataBucket::InCreateSeedsMode() const
{
    return(inCreateSeedsMode);
}

inline void mgnGMeshGuiDataBucket::SetEdgeDensityMethod(const qint8 in_data)
{
    edgeDensityMethod = in_data;
}


inline void mgnGMeshGuiDataBucket::SetEdgeDensityStatus(const qint8 in_data)
{
    edgeDensityStatus = in_data;
}

inline void mgnGMeshGuiDataBucket::SetEdSeedsBySize(const qint8 in_data)
{
    edSeedsBySize = in_data;
}

inline void mgnGMeshGuiDataBucket::SetEdgeDensityLenRatio(const double in_data)
{
    edgeDensityLenRatio = in_data;
}

inline void mgnGMeshGuiDataBucket::SetMeshSeedsDisplay(const bool in_data)
{
    meshSeedsDisplay = in_data;
}

inline void mgnGMeshGuiDataBucket::SetMeshSmoothOn(const bool in_data)
{
    meshSmoothOn = in_data;
}

inline void mgnGMeshGuiDataBucket::SetMeshSmoothIterations(const int in_data)
{
    meshSmoothIterations = in_data;
}


inline void mgnGMeshGuiDataBucket::SetMeshSmoothTolFactor(const double in_data)
{
    meshSmoothTolFactor = in_data;
}


inline void mgnGMeshGuiDataBucket::SetInCreateSeedsMode(const bool in_data)
{
    inCreateSeedsMode = in_data;
}

//
// Include inline functions, if inlining is on.  This #include must follow
// the class definition, in fact, it should be the last directive before the
// Final endif.
//

#endif  // #ifdef mgnGMeshGuiDataBucket_h