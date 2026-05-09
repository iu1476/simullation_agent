/* -*- mode: c++ -*- */
#ifndef ddbDatumCsys_h
#define ddbDatumCsys_h

// Includes

// Begin local includes
#include <ddbDatum.h>
#include <odiKDatumShortcut.h>

//Forward Declarations 
class dtuNodesPackage;
struct dtuNodesCoordPackage;
struct dtu6dofNodeCoord;

// Class definition

class ddbDatumCsys : public ddbDatum
{
public:
    ddbDatumCsys(const odiKDatumShortcut& sc);
    ddbDatumCsys();

    dtuDatumCsysType GetCsysType() const;
    void SetCsysType(dtuDatumCsysType);

    gslPoint GetOrigin() const;
    gslVector GetXaxis() const;
    gslVector GetYaxis() const;
    gslVector GetZaxis() const;

    void SetOrigin(const gslPoint&);
    void SetXaxis(const gslVector&);
    void SetYaxis(const gslVector&);
    void SetZaxis(const gslVector&);

    void GetOrigin(float&, float&, float&) const;
    void GetXaxis(float&, float&, float&) const;
    void GetYaxis(float&, float&, float&) const;
    void GetZaxis(float&, float&, float&) const;

    void SetOrigin(float, float, float);
    void SetXaxis(float, float, float);
    void SetYaxis(float, float, float);
    void SetZaxis(float, float, float);

    QString GetLabels() const;
    QString GetNodeInfo() const;

    // Dynamic System (3 Nodes)
    bool IsDynamicSystem() const;
    bool Is3nodedSystem() const;
    bool Is3nodedCircSystem() const;
    const dtuNodesPackage& ConstNodesPackage() const;
    void Regenerate(const dtuNodesCoordPackage&,
        bool forDisplaySystem = false);


    // 6 DOF Node System
    bool Is6dofNodeSystem() const;
    int ConstInstanceID() const;
    int ConstNodeLabel() const;
    void Regenerate(const dtu6dofNodeCoord&,
        bool forDisplaySystem = false);

private:
};

COWCOW_DECL(ddbDatumCsys);

#endif // ddbDatumCsys_h