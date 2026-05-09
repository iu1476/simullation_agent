/* -*- mode: c++ -*- */
#ifndef gmlIdChangeMaps_h
#define gmlIdChangeMaps_h

// this is a container of maps

// Begin local includes
#include <omiIntTable.h>
#include <cowListInt.h>
#include <gmlEntityChanges.h>

// End local includes

enum gmlIdChangeStatus
{
    gml_NEED_UPDATE,
    gml_NO_UPDATE,
    gml_INVALID_UPDATE
};

class gmlIdChangeMaps
{
public:

    // Constructor
    gmlIdChangeMaps();
    ~gmlIdChangeMaps();

    void ClearAll();
    void Print()const;
    void UpdateTimestamp();
    gmlIdChangeStatus UpdateStatus(double timestamp);

    void SetInvalidUpdate(bool flag) { invalidUpdate = flag; }

    gmlEntityChanges vertexChanges;
    gmlEntityChanges coedgeChanges;
    gmlEntityChanges faceChanges;
    gmlEntityChanges cellChanges;

    double from_timestamp;
    double to_timestamp;

private:
    bool IsEmpty()const;

    gmlIdChangeMaps(const gmlIdChangeMaps& obj);
    // in certain cases even if no entity is flagged as changed we need to 
    // recover the display. A known case, is restoring all the virtual entities,
    // where all gcs existed before restoring the virtual entities  
    bool invalidUpdate;
};

#endif