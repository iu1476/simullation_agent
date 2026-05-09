/*   -*- mode: c++ -*-   */
#ifndef inpMSurfaceMap_h
#define inpMSurfaceMap_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: inpMSurfaceMap
//

// Includes

// Forward declarations

class inpMIdMap;
class inpMSurfaceMap;
class inpMSurfaceMapSIT;

// Begin local includes

#include <inpMSurface.h>
#include <cowListString.h>
#include <cowMap.h>

// Map definitions

COWMAP_SORTED_ITER_DECL(QString, inpMPartInstanceSurfaceMap, inpMMapInstance2PartInstanceSurfaceMap);

// Class definitions

///////////////////////////////////////////////////////////////////////////////

class inpMSurfaceMap
{
public:

    inpMSurfaceMap();
    inpMSurfaceMap(aioistream&);
    void Print(aioostream&) const;

    const inpMAssemblyInstanceSurface& ConstGetAssemblyInstanceSurface(
        const QString& surfaceName) const;

    bool HasInstanceInPartInstanceSurfaceMap(const QString& instanceName) const
    {
        return instance2PartInstanceSurfaceMap.IsMember(instanceName);
    }

    const inpMPartInstanceSurface& ConstGetPartInstanceSurface(
        const QString& instanceName,
        const QString& surfaceName) const;

    const inpMPartInstanceSurfaceMap& ConstGetPartInstanceSurfaceMap(
        const QString& instanceName) const
    {
        return instance2PartInstanceSurfaceMap.ConstGet(instanceName);
    }

    const inpMPartInstanceSurfaceMap& ConstGetPartInstanceSurfaceMapDefault(
        const QString& instanceName, const inpMPartInstanceSurfaceMap& defaultMap) const
    {
        if (instance2PartInstanceSurfaceMap.IsMember(instanceName))
            return instance2PartInstanceSurfaceMap.ConstGet(instanceName);
        else
            return defaultMap;
    }


    void InsertPartInstanceSurface(
        const QString& surfaceName,
        const QString& instanceName,
        const inpMPartInstanceSurface&);

    void InsertAssemblyInstanceSurface(
        const QString& surfaceName,
        const inpMAssemblyInstanceSurface&);

    void InsertPartInstanceSurfaceMap(const QString& instanceName,
        const inpMPartInstanceSurfaceMap&);

    bool IsMemberPartInstanceSurface(
        const QString& instanceName,
        const QString& surfaceName) const;

    bool IsMemberAssemblyInstanceSurface(const QString& surfaceName) const;

    void Renumber(const inpMIdMap& elemMap, const inpMIdMap& nodeMap,
        bool inverse = false);
    void Cleanup(const inpMIdMap& elemMap, const inpMIdMap& nodeMap);
    void CleanupAndRenumber(const inpMIdMap& elemMap,
        const inpMIdMap& nodeMap,
        bool inverse, bool cleanUpOnly);

    const inpMMapInstance2PartInstanceSurfaceMap&
        ConstGetInstance2PartInstanceSurfaceMap() const {
        return instance2PartInstanceSurfaceMap;
    }

    const inpMAssemblyInstanceSurfaceMap&
        ConstGetAssemblyInstanceSurfaceMap() const {
        return assemblyInstanceSurfaceMap;
    }
    void Merge(const inpMSurfaceMap&);
    void MergeAssemblyInstanceSurface(const QString& surfaceName,
        const inpMAssemblyInstanceSurface&);
    void MergePartInstanceSurface(const QString& instanceName,
        const QString& surfaceName,
        const inpMPartInstanceSurface&);
    void ChangeInstanceName(const QString& from, const QString& to);

    void RemoveQuotes();
private:

    inpMMapInstance2PartInstanceSurfaceMap instance2PartInstanceSurfaceMap;
    inpMAssemblyInstanceSurfaceMap assemblyInstanceSurfaceMap;
};

#endif