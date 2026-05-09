/* -*- mode: c++ -*- */
#ifndef dtmKDatum_h
#define dtmKDatum_h

//
// Begin Local Includes
//
#include <dtmCDatumRef.h>
#include <QString>
#include <dtuDatumEnums.h>
#include <omuVarrayPtr.h>

//
// Forward Declarations.
//

class dtfHitRecord;
class dtuDatum;
class gdyEditor;
class ftrPrimaryObject;
class ftrFeatureList;

//
// Class definition
// a temporary object to access datums created on a primary object
//

class dtmKDatum
{
public:
    // Constructors, Destructor
    dtmKDatum();

    dtmKDatum(const ftrPrimaryObject& po, // accessor primary object
        const QString& modelName,
        const dtmCDatumRef& ref);

    dtmKDatum(const ftrPrimaryObject& po, // accessor primary object
        const QString& modelName,
        const dtfHitRecord& hit);

    const dtmCDatumRef& Ref() const { return _ref; }

    dtuDatum* MakeDatum() const;

    void Highlight(gdyEditor*, bool show, int highlightLvl = 1) const;

    bool IsValid() const;

    dtuDatumType GetType() const;
    dtuDatumCsysType GetCsysType() const; //returns dtu_UNKNOWN if not a csys
    QString GetFullName(QString sep = " ") const;

    void GetHitRecords(omuVarrayPtr& recs);

private:
    const ftrFeatureList* _owner_flist; // 0
    const ftrFeatureList* _accessor_flist; // 8, 1
    int _instId; // 16, 4 Needed for ease of manipulation internally; could be enhanced later to be a list.
    dtmCDatumRef _ref; // 24
};

#endif  // #ifdef dtmKDatum_h