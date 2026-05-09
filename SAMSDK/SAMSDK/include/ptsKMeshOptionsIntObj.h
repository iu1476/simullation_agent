/* -*- mode: c++ -*- */
#ifndef ptsKMeshOptionsIntObj_h
#define ptsKMeshOptionsIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <sesCDisplayOptions.h>

//
// Forward declarations 
//
class omuPrimitive;
class omuArgument;
class dgpKScene;

//
// Class definition
//

class ptsKMeshOptionsIntObj : public  omuInterfaceObj
{
public:
    // Constructors, Destructor

    ptsKMeshOptionsIntObj(const omuShortcut&, dgpKScene* scn);
    ptsKMeshOptionsIntObj(const ptsKMeshOptionsIntObj& copy);
    ~ptsKMeshOptionsIntObj();

    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Used for dynamic typing.
    static const char* TypeName();

    //
    // Overridden virtual copy constructor
    //
    virtual omuPrimitive* Copy() const;

    //////////////////////////////////////////////////////////////
    // Methods
    omuPrimitive* SetValues(omuArguments&);

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* NodeLabels();
    omuPrimitive* ElementLabels();
    omuPrimitive* MeshVisibleEdges();
    omuPrimitive* FeatureAngle();
    omuPrimitive* MeshEdgesInShaded();
    omuPrimitive* MeshTechnique();
    omuPrimitive* Seeds();
    omuPrimitive* GeometryInBottomUp();
    omuPrimitive* GeometryInNonBottomUp();
    omuPrimitive* MeshHighlightWithDepth();

private:
    const sesCDisplayOptions& GetDisplayOptions() const;
    void SetDisplayOptions(const sesCDisplayOptions& dO);

    dgpKScene* scene; // 584, 73
    bool  inAssembly; // 592
};

#endif  // #ifdef ptsKMeshOptionsIntObj_h