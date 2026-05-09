// -*- Mode: C++ -*-
#ifndef gmlBaseSketch_h
#define gmlBaseSketch_h

// Begin local includes
#include <typTypeTag.h>
#include <idbUtils.h>
#include <dbmPtrAdo.h>
#include <clsUid.h>
#include <cowIntrusiveCountedBase.h>
#include <omuxoObjVarray.h>
#include <omuPrimEnum.h>
#include <QString>

// Forward declarations
class gslMatrix;

class clsWriteVisitor;
class clsClassRegistrar;
class clsReadVisitor;
class gmlToolGeometry;
class gmlGeometricModel;
class gslPoint;
class gslVector;
class gslStLine;

enum gmlSketchOrientation
{
    gml_SketchOnRight = 0,
    gml_SketchOnLeft,
    gml_SketchOnTop,
    gml_SketchOnBottom
};


// Class definition

// This class represents a scene that has a gdy_Editor.
class gmlBaseSketch : public cowIntrusiveCountedBase
{
public:
    //reasons a sketch may fail
    enum Failure {
        Success,
        NoProfiles,
        OpenProfile,
        IntersectingProfiles,
        MultipleProfiles,
        NoCenterLine,
        IntersectsCenterLine,
        NoAxisymmCenterLine,
        MultipleCenterLines,
        MultipleConstructionLines,
        SharpCornerAtStartEnd,
        SystemError,
        MultipleConstructionSpots,
        MultipleTwistCenters,
        NoTwistCenter,
        ProfileBuildFailed
    };

    enum MakePathsOptions 
    {
        CheckForIntersections,
        NoCheckForIntersections
    };

    gmlBaseSketch();
    virtual ~gmlBaseSketch();

    virtual gmlBaseSketch* DeepCopy() const
    {
        return (gmlBaseSketch*)DDBDeepCopyPtr(this, DynTypeId());
    }

    virtual gmlBaseSketch* DeepCopy(int newid);

    virtual uint GetID() const;
    virtual void SetID(uint id);

    virtual const gslMatrix* RigidTransform()const;
    virtual  void  SetRigidTransform(const gslMatrix&) = 0;

    bool IsIdenticalTo(const gmlBaseSketch& other) const;

    virtual double GetSheetSize() const = 0;            // return sheet size

    //Interface for creating wires from sketch entities

    virtual int NmrProfiles() const = 0;
    virtual double GetTimeStamp() const = 0;
    virtual bool IsValidAnalyticRigidSurfSketch(QString& failure_reason,
        bool check_for_revolved_surfs = false) const = 0;

    virtual bool GetProfileHandle(gslPoint&) const = 0;

    virtual  bool FindVertex(const int,                 // vertex id
        gslPoint&) const = 0;           // point

    virtual bool TangentAtProfileStart(gslPoint& start_pos, gslVector& tangent) const { return true; }
    virtual bool TangentAtProfileEnd(gslPoint& end_pos, gslVector& tangent) const;

    virtual gmlToolGeometry* WireFromSketch1(int prof_index = 1,
        bool check_self_intersections = true,
        bool uniteIndvEdge = false) = 0;

    virtual gmlGeometricModel* WireFromSketch(int prof_index = 1,
        bool check_self_intersections = true,
        bool uniteIndvEdge = false) = 0;

    virtual gmlToolGeometry* ShellFromSketch(void) = 0;


    virtual bool MakeProfile(const int) = 0;                // geom id

    virtual bool MakeSection(                             // closed section
        Failure* = NULL) = 0;                        // optional error indicator

    virtual bool MakePath(                                // precisely 1
        Failure* = NULL) = 0;                        // optional error indicator

    virtual bool MakeSweepPath(                           // precisely 1
        Failure* = NULL) = 0;                        // optional error indicator
        // as above + if closed, path must be tangent continuous

        // makes N profiles (not necessarily connected)
    virtual int MakePaths(                              // 1 or more, returns nmr
        MakePathsOptions opt = CheckForIntersections) = 0;

    virtual bool IsUniqueCenterLine(
        Failure* = NULL) const = 0;               // optional error indicator

    virtual bool MakeCenterLine(gslPoint&,            // 1st point on line
        gslPoint&,            // 2nd point on line
        bool&,                 // is prof on left of line
        Failure* = NULL,      // optional error indicator
        bool axiSym = false) = 0;

    virtual bool TestValidCenterLine(const gslPoint&,      // 1st point on line
        const gslPoint&,      // 2nd point on line
        bool&,                 // is prof on left of line
        Failure* = NULL) const = 0; // optional error indicator

///Support For twist

    virtual bool MakeTwistCenter(gslPoint&, Failure* = NULL) = 0;

    virtual bool IsUniqueTwistCenter(Failure* = NULL) const = 0;

    ///Support for revolve

    virtual bool FindPointNotOnLine(const gslStLine&, gslPoint& handle) const = 0;


    ///Support for projection
    // delete any unused ref geoms
    virtual void DeleteUnusedReferences(
        int nmr_to_pardon = 0) = 0;           // pardon first N ref geoms

        // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    gmlBaseSketch(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


typedef omuPrimEnum<gmlSketchOrientation, 1> gmlOrientationConst;

OMUxoOBJVARRAY_DECL(gmlBaseSketch, gmlBaseSketchArray);

DBMPTRADO_DECL(gmlBaseSketch, gmlBaseSketchAdo);


#endif