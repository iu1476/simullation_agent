/* -*- mode: c++ -*- */
#ifndef gdyDisplayRep_h
#define gdyDisplayRep_h

//
// Includes
//

// Begin local includes

#include <omuTablePtr.h>
#include <omuAtom.h>
#include <omuVarrayInt.h>
#include <omuObjVarray.h>
#include <omuObjTable.h>
#include <QString>
#include <cowMapUint2String.h>
#include <sesCDisplayOptions.h>

// Forward Declarations
class gdyDisplayData;

// Instantiators for the typed versions of omuVarrayPtr and omuTablePtr
typedef omuObjVarray<gdyDisplayData>        gdyDisplayDataVarray;
typedef omuObjTable<gdyDisplayDataVarray>    gdyDisplayDataTable;



class gdyDisplayRep
{

public:
    // Constructor, Destructor
    gdyDisplayRep(const sesCDisplayOptions& dispOpt);
    virtual ~gdyDisplayRep();

    // Add-Remove Methods
    void AddDisplayData(uint geomDataId, gdyDisplayData*);
    bool RemoveInstanceDisplayData(uint geomDataId);

    void ClearAllData();

    bool RemoveGeom(uint instanceId, gdyDisplayData* out = NULL);
    bool RemoveMesh(uint instanceId, gdyDisplayData* out = NULL);
    bool RemoveDatum(uint instanceId, gdyDisplayData* out = NULL);

    // Get methods
    gdyDisplayData* GetGeom(uint instanceId) const;
    gdyDisplayData* GetMesh(uint instanceId) const;
    gdyDisplayData* GetDatum(uint instanceId) const;

    // Replace (Warning: This method deletes the existing data)
    bool ReplaceDisplayData(uint geomDataId, gdyDisplayData* d);

    // Access
    void GetDisplayDataTypes(uint geomDataId, omuVarrayInt*) const;

    // Display Data Ids are the same as geomDataIds used by the evaluated model
    void GetDisplayDataIds(omuVarrayInt*) const;

    // Get display data varray
    const gdyDisplayDataVarray* DisplayDataVarray(uint geomDataId) const
    {
        return displayData_table[geomDataId];
    }

    // Add instance names
    void SetInstanceName(int instId, const QString& name);
    QString GetInstanceName(int instId) const;
    uint GetInstanceId(const QString& name) const;
    bool NameExists(uint instId) const { return instNameMap.IsMember(instId); }

    // Private (wanna-be) methods
    bool RemoveDisplayDataByType(uint geomDataId, omuAtom t,gdyDisplayData* out = NULL);
    gdyDisplayData* GetDisplayDataByType(uint geomDataId, omuAtom t) const;
    gdyDisplayData* GetDisplayDataByType(uint geomDataId, const char* s) const;
    double TimeStamp() const { return _timestamp; }
    void ResetTimeStamp();
    const sesCDisplayOptions& DisplayOptions()const { return displayOptions; }
    void SetDisplayOptions(const sesCDisplayOptions& disp)
    {
        displayOptions = disp;
    }

    void SetInstanceNameMap(const cowMapUint2String& in_instNameMap)
    {
        instNameMap = in_instNameMap;
    }
private:

    // List of gdyDisplayData (geomDataId -> omuVarray of gdyDisplayData*)
    gdyDisplayDataTable  displayData_table; // 8
    cowMapUint2String instNameMap; // 48
    double _timestamp; // 72, 9

    sesCDisplayOptions displayOptions; // 80

    //////////////////
    // Hidden
    gdyDisplayRep(const gdyDisplayRep&);
    gdyDisplayRep& operator=(const gdyDisplayRep&);
    int operator==(const gdyDisplayRep&) const;
    int operator!=(const gdyDisplayRep&) const;
};

#endif  // #ifdef gdyDisplayRep_h