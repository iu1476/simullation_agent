/* -*- mode: c++ -*- */
#ifndef asoKPartInstIntObj_h
#define asoKPartInstIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <bdoTypes.h>
/*
#include <brp_HitRecord.h>
#include <bmgHitRecord.h>
*/
#include <QString>
#include <ftrPrimaryObjShortcut.h>
//
// forward def
//
class asoFPartInstance;
class omuPrimitive;
class omuArguments;

//
// Class definition
//

class asoKPartInstIntObj : public omuInterfaceObj
{
  public:
    // Constructors, Destructor

    asoKPartInstIntObj(const omuShortcut &,
                        const ftrPrimaryObjShortcut &,
                        const QString& modelName,
                        int instId);
    asoKPartInstIntObj(const omuShortcut&,
                        const ftrPrimaryObjShortcut&,
                        const QString& instName);
    ~asoKPartInstIntObj();

    // ConvertConstraints
    omuPrimitive* ConvertConstraints(omuArguments &args);

    // relative displacement
    omuPrimitive *Translate( omuArguments &args); // 3 component
    omuPrimitive *RotateAboutPoint( omuArguments &args); 
    omuPrimitive *RotateAboutAxis( omuArguments &args); 
    omuPrimitive* TranslateTo(omuArguments &args);

    // To be made obsolete
    omuPrimitive* ParallelFace(omuArguments &args);    
    omuPrimitive* AlignFace(omuArguments &args);    
    omuPrimitive* ParallelEdge(omuArguments &args);    
    omuPrimitive* AlignEdge(omuArguments &args);    
    omuPrimitive* Coaxial(omuArguments &args);    


    // data query for interactions
    omuPrimitive *RefNode(); // ref node label for rigid parts
    omuPrimitive *AnalysisType(); // ANALYTIC_RIGID_SURFACE, etc, see
                                   //prtK_PartCmd.h
    omuPrimitive *GetTranslation(omuArguments &args);
    omuPrimitive *GetRotation(omuArguments &args);
    omuPrimitive *Query(omuArguments &args);
    omuPrimitive *QueryProperties(omuArguments &args);

    // use setValues to set it
    omuPrimitive* GetGeometryValidity() const;

    omuPrimitive* IsLightweight() const;    

    // assembly.instance['lug-1'].part
    omuPrimitive* GetPart(void);
    omuPrimitive* GetPartName(void);

    omuPrimitive *CheckGeometry (omuArguments &);

    // assembly.instance['lug-1'].edge
    omuPrimitive* GetEdge(void);
    omuPrimitive* GetFace(void);
    omuPrimitive* GetCell(void);
    omuPrimitive* GetVertex(void);
    omuPrimitive* GetRefPoint(void);
    omuPrimitive* GetName(void);

	// virtual topology ignored entities

    omuPrimitive* GetIgnoredEdge(void); // assembly.instance['inst-1'].ignoredEdges
    omuPrimitive* GetIgnoredVertex(void); // assembly.instance['inst-1'].ignoredVertices
    
    // assembly.instance['lug-1'].element
    omuPrimitive* GetElement(void);
    omuPrimitive* GetNode(void);
    omuPrimitive* GetElemFace(void);   // .elemFaces
    omuPrimitive* GetElemEdge(void);   // .elemEdges
    omuPrimitive* GetElemFaceFromMask(void);   // .elemFacesMask
    omuPrimitive* GetElemEdgeFromMask(void);   // .elemEdgesMask
    omuPrimitive* GetSurface(void);
    omuPrimitive* GetSet(void);
    omuPrimitive* GetSkin(void);
    omuPrimitive* GetStringer(void);
    omuPrimitive* GetGeometrySet(void); // deprecated
    omuPrimitive* GetNodeSet(void); // deprecated
    omuPrimitive* GetElementSet(void); // deprecated

    // assembly.instance['lug-1'].ip
    omuPrimitive* GetIP(void);
    omuPrimitive *InterestingPoint (omuArguments &);

    // assembly.instance['lug-1'].datum
    omuPrimitive* GetDatum(void);

    // Edit an instance
    // a.instance['lug-1'].replace(instanceOf = p2, applyConstraints = ON);
    omuPrimitive* Replace(omuArguments& args);

    static const char *TypeName();    // used for dynamic typing.

    bdoId InstId() const {return _instId;}

    const asoFPartInstance* ConstGetPartInstance()const;
    const ftrPrimaryObjShortcut& GetAssemblyShortcut()const {
        return _primaryObjShortcut;}

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;

    QString CommandPath(const QString & path,
                           const QString& method,
                           omuArguments &) const;

    
    omuPrimitive *SetValues(omuArguments & args);

  protected:

private:
    void PrintDOFMessage(bool use_name) const;

    bdoId _instId;           // ID of the PartInstance this object represents
    QString _modelName;
    ftrPrimaryObjShortcut _primaryObjShortcut;
    ftrPrimaryObjShortcut GetPartShortcut()const;

    bool IsGeomPartInstance() const; 
};


#endif  // #ifdef asoKPartInstIntObj_h
