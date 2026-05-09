/* -*- mode: c++ -*- */
#ifndef ftsKFeatureFragment_h
#define ftsKFeatureFragment_h

//
// Begin Local Includes
//
#include <ftrPrimaryObjFragment.h>


//
// Forward Declarations
//
class omuPrimitive;
class omuArguments;
class ftrFeatureList;
class ftrCmdClient;
class ftrFeature;

//
// Constants
//

//
// Class definition
//

class ftsKFeatureFragment : public ftrPrimaryObjFragment
{
public:
    // Constructors, Destructor

    ftsKFeatureFragment();
    ~ftsKFeatureFragment();

    // Methods
    omuPrimitive* Regenerate(omuArguments&);
    omuPrimitive* Restore(omuArguments&);
    omuPrimitive* Backup(omuArguments&);
    omuPrimitive* FeatureListInfo(omuArguments&);
    omuPrimitive* PrintRegenerationWarnings(omuArguments&);
    omuPrimitive* ResumeAllFeatures(omuArguments&);
    omuPrimitive* ResumeLastSetFeatures(omuArguments&);
    omuPrimitive* DeleteAllFeatures(omuArguments&);

    omuPrimitive* DeleteFeatures(omuArguments&);
    omuPrimitive* SuppressFeatures(omuArguments&);
    omuPrimitive* ResumeFeatures(omuArguments&);

    omuPrimitive* SaveGeometryCache(omuArguments&);
    omuPrimitive* ClearGeometryCache(omuArguments&);
    omuPrimitive* PrintCachedStates(omuArguments&);
    omuPrimitive* GetNumberOfCachedStates();

    ///
    // Process feature list for mdb upgrade. This method is called from
    // python code Converter.py to make features out of date and upgrade
    // related stuff.
    //
    // Internal API.
    //
    omuPrimitive* ProcessFeatureListForMdbUpgrade(omuArguments&);

    ///
    // Allows adding features even if the primary object is locked.
    //
    // Internal API.
    //
    omuPrimitive* AllowFeatureCreationWhenLocked(omuArguments&);

    // Members
    omuPrimitive* GetFeatureByName();
    omuPrimitive* GetFeatureById();

    QString CommandPath(const QString& path, const QString& method, omuArguments&) const;

    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
private:

    bool CheckClientData();

    // FeatureList Client etc.
    ftrFeatureList* flist;
    ftrCmdClient* client;
};


#endif  // #ifdef ftsKFeatureFragment_h