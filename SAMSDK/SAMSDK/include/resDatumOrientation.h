#ifndef resDatumOrientation_h
#define resDatumOrientation_h

// Begin local includes
#include <dtuDatumCsys.h>
#include <dtuNodesPackage.h>
// End local includes

#define RES_OR_DEF_TOL 10E-6
#define RES_OR_PROJECTION_TOL .866

// Forward declarations

class resDatumOrientation : public dtuDatumCsys
{
public:

    resDatumOrientation();
    resDatumOrientation(const resDatumOrientation&);
    resDatumOrientation(const dtuDatumCsys& sys,
        unsigned int project22AxisIndex = 1,
        double projectionTolCosine = RES_OR_PROJECTION_TOL);
    resDatumOrientation(const dtuDatumCsys& sys,
        const float* coords,
        double TOL, // = RES_OR_DEF_TOL,
        unsigned int project22AxisIndex,
        double projectionTolCosine);

    unsigned int project22AxisIndex() const { return m_project22AxisIndex; }
    double projectionTolCosine() const { return m_projectionTolCosine; }

    const float* coords() const { return m_coords; }
    void SetCoords(const float* coords)
    {
        m_coords = coords;
    }

    gslMatrix ResultsTransform(const gslPoint& p,
        const double TOL = RES_OR_DEF_TOL) const;
    // uses point from spatialLocation
    gslMatrix ResultsTransform(unsigned int pointIndex) const;
    // gslMatrix ResultsTransform( unsigned int pointIndex,
    //                              const double TOL = RES_OR_DEF_TOL) const;

    // NumData(), Dimension() available on spatialLocation() 

    resDatumOrientation& operator = (const resDatumOrientation&);
    friend bool operator==(const resDatumOrientation&, const resDatumOrientation&);
    int operator-(const resDatumOrientation& rhs)const;


protected:

private:
    unsigned int m_project22AxisIndex;
    const float* m_coords;
    double m_TOL;
    double m_projectionTolCosine;
    typTypeTag m_dynType;
    dtuNodesPackage m_nodesPackage;
    int m_instId, m_nodeId;
};


#endif