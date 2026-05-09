/* -*- mode: c++ -*- */
#ifndef utlRegionMassProps_h
#define utlRegionMassProps_h

// Begin Local Includes
#include <utlEnums.h>
#include <QString>
#include <cowList.h>

// Class declaration
class utlRegionMassProps
{ 
public:

    utlRegionMassProps();
    
    utlRegionMassProps(uint instanceId, utlEntityTypeEnm entityType);

    utlRegionMassProps(bool summaryStats);

    ~utlRegionMassProps();

    uint GetInstanceId() const { return m_InstanceId; }
    utlEntityTypeEnm GetEntityType() const { return m_EntityType; }

    bool IsSummary()const { return m_Summary; }

    bool MIAboutCM() const { return m_MIAboutCM; }

    void EvaluateMI();

    //Copy constructors
    utlRegionMassProps(const utlRegionMassProps &iMassProps);
    utlRegionMassProps &operator=( const utlRegionMassProps &iMassProps );

    //this operator does not consider instance ID, entity type, sectionName. 
    //These variables have the same value as the original(this)
    //mass props object.
    //Make sure the moments of inertia are about the same point before summing them up.
    utlRegionMassProps &operator+=( const utlRegionMassProps &iMassProps );

private:
    // Data Members
    uint m_InstanceId; // 0 part or instance id
    bool m_Summary; // 4
    utlEntityTypeEnm m_EntityType; // 8, 2

    bool operator==(const utlRegionMassProps &) const;
    bool operator!=(const utlRegionMassProps &) const;

    void EvaluateMIAboutPoint(double iXCoord, double iYCoord, double iZCoord);

public:
    double m_Mass;                // 16, 2 mass
    double m_MassFromAreaDensity; // 24, 3 mass due to area density
    double m_Volume;              // 32, 4 volume = solid + shell
    double m_Area;                // 40, 5 area = solid faces + shell faces
    double m_ShellFacesArea; // 48, 6
    double m_SolidFacesArea; // 56, 7
    double m_AreaCentroid[3]; // 64, 8; 72, 9; 80, 10 centroid CG_X, CG_Y, CG_Z
    double m_ShellFacesCentroid[3]; // 88, 11; 96, 12; 104, 13
    double m_SolidFacesCentroid[3]; // 112, 14; 120, 15; 128, 16
    double m_VolumeCentroid[3]; // 136, 17; 144, 18; 152, 19
    double m_CenterOfMass[3]; // 160, 20; 168, 21; 176, 22

    // moment of inertia
    // MI_XX, MI_YY, MI_ZZ,
    // MI_XY, MI_YZ, MI_ZX;
    double m_MomentOfInertia[6]; // 184, 23

    //moment of inertia
    double m_MomentOfInertiaAbtPt[6]; // 232, 29

    bool m_MIAboutCM;   // 280 moment of inertia about center of mass
    double m_MIAboutPtCoords[3]; // 288, 36; 296, 37; 304, 38 moment of inertia about point
    
    QString m_SectionName; // 312, 39; 320, 40
};

COWLIST_DECL(utlRegionMassProps, utlRegionMassPropsList);

#endif  // ifndef utlRegionMassProps_h
