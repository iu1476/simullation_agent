/* -*- mode: c++ -*- */
#ifndef ftrAccessor_h
#define ftrAccessor_h

// Begin Local Includes
#include <cowListInt.h>
#include <QString>
#include <cowListString.h>
//
// Forward Declarations
//
class ftrPrimaryObject;
class ftrFeatureList;

// Class definition
//
template <class T> class ftrAccessor
{
public:

    //get number of that type
    static int GetNumber(const ftrFeatureList& fl, bool activeOnly = false, bool includeExcluded = true);

    // active means not failed, not suppressed
    static int GetNumberActive(const ftrFeatureList& fl);

    // get a single feature
    static const T* ConstGetActive(const ftrFeatureList& fl, int id);

    static const T* ConstGetActive(const ftrFeatureList& fl, const QString& name);

    static const T* ConstGet(const ftrFeatureList& fl, int id, bool activeOnly = false, bool includeExcluded = true);

    static const T* ConstGet(const ftrFeatureList& fl, const QString& name, bool activeOnly = false, bool includeExcluded = true);

    //get ids
    static cowListInt GetActiveIds(const ftrFeatureList& fl);

    static cowListInt GetIds(const ftrFeatureList& fl, bool activeOnly = false, bool includeExcluded = true);

    // get names
    static cowListString GetActiveNames(const ftrFeatureList& fl);

    static cowListString GetNames(const ftrFeatureList& fl, bool activeOnly = false, bool includeExcluded = true);

    // Get id from name and vice-versa
    static int GetId(const ftrFeatureList& fl, const QString& name);

    static QString GetName(const ftrFeatureList& fl, int id);

    static cowListInt GetActiveIdsForSimulation(const ftrFeatureList& fl);

    static cowListString GetActiveNamesForSimulation(const ftrFeatureList& fl);
};

#endif