#ifndef odmFreeBodyData_h
#define odmFreeBodyData_h

//
// Begin Local includes
//

#include <odmBaseDataSet.h>
#include <odmBaseDefs.h>

//
// SECTION: Class definition
//

class odmFreeBodyData : public odmBaseDataSet 
{
public:
    odmFreeBodyData();
    ~odmFreeBodyData();

    void Initialize();
    odmVector& ResultantForce() { return m_resultantForce; }
    odmVector& ResultantMoment() { return m_resultantMoment; }
    odmVector& Comp1Force() { return m_comp1Force; }
    odmVector& Comp2Force() { return m_comp2Force; }
    odmVector& Comp3Force() { return m_comp3Force; }
    odmVector& Comp1Moment() { return m_comp1Moment; }
    odmVector& Comp2Moment() { return m_comp2Moment; }
    odmVector& Comp3Moment() { return m_comp3Moment; }
    odmVector& RealCentroid() { return m_realCentroid; }
    odmVector& ExagCentroid() { return m_exagCentroid; }
    odmVector& OrigCentroid() { return m_origCentroid; }
    odmVector& ForceComponents() { return m_forceComponents; }
    odmVector& MomentComponents() { return m_momentComponents; }
    odmVector& Axis1() { return m_axis1; }
    odmVector& Axis2() { return m_axis2; }
    odmVector& Axis3() { return m_axis3; }
    float& HeatFlowRate() { return m_heatFlowRate; }
    const odmVector& GetResultantForce() const
    {
        return m_resultantForce;
    }
    const odmVector& GetResultantMoment() const
    {
        return m_resultantMoment;
    }
    const odmVector& GetComp1Force() const
    {
        return m_comp1Force;
    }
    const odmVector& GetComp2Force() const
    {
        return m_comp2Force;
    }
    const odmVector& GetComp3Force() const
    {
        return m_comp3Force;
    }
    const odmVector& GetComp1Moment() const
    {
        return m_comp1Moment;
    }
    const odmVector& GetComp2Moment() const
    {
        return m_comp2Moment;
    }
    const odmVector& GetComp3Moment() const
    {
        return m_comp3Moment;
    }
    const odmVector& GetRealCentroid() const
    {
        return m_realCentroid;
    }
    const odmVector& GetExagCentroid() const
    {
        return m_exagCentroid;
    }
    const odmVector& GetOrigCentroid() const
    {
        return m_origCentroid;
    }
    const odmVector& GetForceComponents() const
    {
        return m_forceComponents;
    }
    const odmVector& GetMomentComponents() const
    {
        return m_momentComponents;
    }
    const odmVector& GetAxis1() const
    {
        return m_axis1;
    }
    const odmVector& GetAxis2() const
    {
        return m_axis2;
    }
    const odmVector& GetAxis3() const
    {
        return m_axis3;
    }
    float GetHeatFlowRate() const
    {
        return m_heatFlowRate;
    }
private:
    odmVector m_resultantForce;
    odmVector m_resultantMoment;
    odmVector m_comp1Force;
    odmVector m_comp2Force;
    odmVector m_comp3Force;
    odmVector m_comp1Moment;
    odmVector m_comp2Moment;
    odmVector m_comp3Moment;
    odmVector m_realCentroid;
    odmVector m_exagCentroid;
    odmVector m_origCentroid;
    odmVector m_forceComponents;
    odmVector m_momentComponents;
    odmVector m_axis1;
    odmVector m_axis2;
    odmVector m_axis3;
    float  m_heatFlowRate;
};


#endif //#ifndef odmFreeBodyData_h