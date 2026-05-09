/* -*- mode: c++ -*- */
#ifndef sctKPartCmd_h
#define sctKPartCmd_h

// Description:
//      This object is not part of the command framework per se, as it is
//      optional. This class is not used by the infrastucture.
//      Logically this object sits in front of python
//      +------+  **********  +--------+  +-----------+  +------------+
//      |      |  *  Part  *  |        |  | Part      |  |            |
//      | Mode |--*  Cmd   *--| Python |--| Interface |--|  bdo_Part  |
//      |      |  *        *  |        |  | Object    |  |            |
//      +------+  **********  +--------+  +-----------+  +------------+
//

// Begin Local Includes
#include <QString>

class omuArguments;
class omuPrimTuple;
class gslPersistentVector;
class rgnKPickRegionStep;
class gcuGeomCommandObj;

class sctKPartCmd  
{
public:
    // Constructors, Destructor
    sctKPartCmd();
    ~sctKPartCmd();

    void AssignSection( const QString& region_str, const QString& section_name);

    void SectionAssignment(
        const QString& regionName, 
        const QString& sectionName, 
        int offsetType, 
        const double offset, 
        const QString &offsetField,
        int thicknessAssignment,
        int beamOriType,
        const gslPersistentVector& beamOriVector,
        const QString& beamOriField,
        int beamOffsetType,
        const gslPersistentVector& beamOffsetVector,
        const QString& beamOffsetField,
        int typ
    );

    void AssignBeamOrientation( const omuPrimTuple& n1);

    void AssignMaterialOrientation(bool isShell, int axis, double angle, int datumId);

    void AssignRebarOrientation(bool isShell, int axis, double angle, int datumId);

    void GetMaterialOrientationCmd(bool isShell, int axis, double angle,
                                   int datumId,  bool forReinforcement,
                                   QString& initStr, omuArguments& args);


    void Reinforcement(const rgnKPickRegionStep*, const QString& reinfName,
                       const QString& sectionName, double offset);

    void EditReinforcement( const rgnKPickRegionStep* regionStep,
                const QString& reinfName, const QString& sectionName,
			    double offset);

    void InitTempVars();

private:
    gcuGeomCommandObj *clientCmdObj; 
    QString partVarName;            // Variable name of the part
};

#endif  // #ifdef sctKPartCmd_h

