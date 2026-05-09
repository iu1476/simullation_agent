/*   -*- mode: c++ -*-   */
#ifndef inpMSurface_h
#define inpMSurface_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: inpMSurface
//

// Includes

// Forward declarations

class aioistream;
class aioostream;
class inpMIdMap;

// Begin local includes

#include <cowListInt.h>
#include <cowListString.h>
#include <cowMap.h>
#include <cowMapString2ListInt.h>
#include <omiIntTableDouble.h>
#include <inpMOmiSet.h>

// Class definitions

///////////////////////////////////////////////////////////////////////////////

COWCOW_DECL(omiIntTableDouble);

class inpMNodeAreaListIT;
class inpMNodeAreaList
{
    friend class inpMNodeAreaListIT;

public:

    inpMNodeAreaList();
    bool Remove(const int& key);
    bool Insert(const int& key, const double& value);
    const double& ConstGet(const int& key) const;
    double& Get(const int& key);
    bool IsMember(const int& key) const;
    int Size() const;
    bool IsEmpty() const;
    void Clear();

private:

    int m_singleId; // 0, 0
    double m_singleArea; // 8, 1
    omiIntTableDoubleCOW m_tbl; // 16, 2
};

class inpMNodeAreaListIT
{
public:

    inpMNodeAreaListIT(const inpMNodeAreaList& t);
    ~inpMNodeAreaListIT();
    void First();
    void Next();
    bool IsDone() const;
    const double& CurrentValue() const;
    int CurrentKey() const;

private:

    int m_pos; // 0, 0
    int m_key; // 4, 1
    double m_value; // 8, 1
    omiIntTableDoubleIT* m_iter; // 16, 2
};

/////////////////////////////////////////////////////////////////

enum inpMSurfaceTypes { ELEMENT, NODE, ANALYTICAL };

class inpMPartInstanceSurface
{
public:
    inpMPartInstanceSurface();
    virtual ~inpMPartInstanceSurface();

    virtual inpMSurfaceTypes Type() const = 0;
    virtual inpMPartInstanceSurface* Copy() const = 0;
    virtual void Add(const inpMPartInstanceSurface&) = 0;
    virtual void Difference(const inpMPartInstanceSurface&) = 0;
    virtual void Intersection(const inpMPartInstanceSurface&) = 0;
    virtual void Print(aioostream&) const = 0;
    virtual void Renumber(const inpMIdMap&, bool inverse = false) = 0;
    virtual void Cleanup(const inpMIdMap&) = 0;
    virtual cowMapString2ListInt ConstGetFaceIdElementIdsMap() const = 0;
    virtual inpMNodeAreaList ConstGetNodeAreaList() const = 0;

    void SetInternal(bool internalPar = true) { internal = internalPar; }
    bool IsInternal() const { return internal; }

    void SetImported() { _imported = true; }
    bool IsImported() const { return _imported; }

private:

    bool internal; // 8
    bool _imported; // 9
};

COWCOW2_DECL(inpMPartInstanceSurface, cowVirtual);

inpMPartInstanceSurfaceCOW CreateSurface(inpMSurfaceTypes type, aioistream& input);
inpMPartInstanceSurfaceCOW CreateSurface(inpMSurfaceTypes type);

class inpMElementFaceIdSurface : public inpMPartInstanceSurface
{
public:

    inpMElementFaceIdSurface();
    inpMElementFaceIdSurface(aioistream&);
    inpMElementFaceIdSurface(const cowMapString2ListInt& faceIdsMap);
    inpMElementFaceIdSurface(const QString& faceId,
        const cowListInt& ids) {
        Add(faceId, ids);
    }

    virtual inpMSurfaceTypes Type() const { return ELEMENT; }
    virtual inpMPartInstanceSurface* Copy() const;
    virtual void Print(aioostream&) const;

    void Add(const QString& faceId, const cowListInt& ids);
    void Add(const QString& faceId, int id);
    void Add(const cowMapString2ListInt&);
    virtual void Add(const inpMPartInstanceSurface&);

    void Difference(const QString& faceId, const cowListInt& ids);
    void Difference(const cowMapString2ListInt&);
    virtual void Difference(const inpMPartInstanceSurface&);

    void Intersection(const QString& faceId, const cowListInt& ids);
    void Intersection(const cowMapString2ListInt&);
    virtual void Intersection(const inpMPartInstanceSurface&);

    virtual void Renumber(const inpMIdMap&, bool inverse = false);
    virtual void Cleanup(const inpMIdMap&);
    virtual cowMapString2ListInt ConstGetFaceIdElementIdsMap() const;

    virtual inpMNodeAreaList ConstGetNodeAreaList() const 
    {
        return inpMNodeAreaList();
    }

private:

    inpMMapString2BlkBitVect faceIdElementIdsMap; // 16
};

// Since inpMPartInstanceSurface is an abstract class, a cowMap cannot
// be formed directly.  The following is a behavioral imitation.
COWMAP_SORTED_ITER_DECL(QString, inpMPartInstanceSurfaceCOW, inpMMapString2SurfaceCOW);

class inpMPartInstanceSurfaceMapSIT; // Forward declaration

class inpMPartInstanceSurfaceMap
{
    friend class inpMPartInstanceSurfaceMapSIT;
public:
    inpMPartInstanceSurfaceMap() {};

    int Size() const { return map.Size(); }
    void Insert(const QString& name, const inpMPartInstanceSurface& surf) {
        map.Insert(name, surf);
    }
    void Remove(const QString& name) { map.Remove(name); }
    bool IsMember(const QString& name) const { return map.IsMember(name); }

    inpMPartInstanceSurface& Get(const QString& name) { return map.Get(name).Get(); }
    const inpMPartInstanceSurface& ConstGet(const QString& name) const {
        return map.ConstGet(name).ConstGet();
    }

    void RemoveQuotes();

private:

    inpMMapString2SurfaceCOW map;
};

// The following imitation iterator is needed because
// inpMPartInstanceSurfaceMap is not a real cowMap.
class inpMPartInstanceSurfaceMapSIT
{
public:
    inpMPartInstanceSurfaceMapSIT(const inpMPartInstanceSurfaceMap& surfMap) :
        iter(surfMap.map) {}

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const { return iter.CurrentKey(); }
    const inpMPartInstanceSurface& CurrentValue() const {
        return
            iter.CurrentValue().ConstGet();
    }

private:
    inpMMapString2SurfaceCOWSIT iter;
};

class inpMNodeAreaSurface : public inpMPartInstanceSurface
{
public:

    inpMNodeAreaSurface();
    inpMNodeAreaSurface(aioistream&);
    inpMNodeAreaSurface(const inpMNodeAreaList&);
    inpMNodeAreaSurface(double area, const cowListInt& ids) {
        Add(ids, area);
    }

    virtual inpMSurfaceTypes Type() const { return NODE; }
    virtual inpMPartInstanceSurface* Copy() const;
    virtual void Print(aioostream&) const;

    void Add(const cowListInt& ids, double area);
    void Add(const inpMNodeAreaList&);
    virtual void Add(const inpMPartInstanceSurface&);

    void Difference(const inpMNodeAreaList&);
    virtual void Difference(const inpMPartInstanceSurface&);

    void Intersection(const inpMNodeAreaList&);
    virtual void Intersection(const inpMPartInstanceSurface&);

    virtual void Renumber(const inpMIdMap&, bool inverse = false);
    virtual void Cleanup(const inpMIdMap&);
    virtual cowMapString2ListInt ConstGetFaceIdElementIdsMap() const {
        return cowMapString2ListInt();
    }
    virtual inpMNodeAreaList ConstGetNodeAreaList() const {
        return nodeAreaList;
    }

private:

    inpMNodeAreaList nodeAreaList;
};

class inpMAnalyticalSurface : public inpMPartInstanceSurface
{
public:

    inpMAnalyticalSurface();
    inpMAnalyticalSurface(aioistream&);

    virtual inpMSurfaceTypes Type() const { return ANALYTICAL; }
    virtual inpMPartInstanceSurface* Copy() const {
        return new inpMAnalyticalSurface(*this);
    }
    virtual void Print(aioostream&) const;

    virtual void Add(const inpMPartInstanceSurface&) {}
    virtual void Difference(const inpMPartInstanceSurface&) {}
    virtual void Intersection(const inpMPartInstanceSurface&) {}
    virtual void Renumber(const inpMIdMap&, bool inverse = false) {}
    virtual void Cleanup(const inpMIdMap&) {}
    virtual cowMapString2ListInt ConstGetFaceIdElementIdsMap() const {
        return cowMapString2ListInt();
    }
    virtual inpMNodeAreaList ConstGetNodeAreaList() const {
        return inpMNodeAreaList();
    }

};

///////////////////////////////////////////////////////////////////////////////

class inpMAssemblyInstanceSurface
{
public:

    inpMAssemblyInstanceSurface();
    inpMAssemblyInstanceSurface(aioistream&);

    void Print(aioostream&) const;

    void Intersection(const inpMAssemblyInstanceSurface&);
    void Intersection(const QString& instanceName,
        const inpMPartInstanceSurface&);
    void Intersection(const inpMNodeAreaSurface&);
    void Difference(const inpMAssemblyInstanceSurface&);
    void Difference(const QString& instanceName,
        const inpMPartInstanceSurface&);
    void Difference(const inpMNodeAreaSurface&);

    void Add(const inpMNodeAreaSurface&);
    void Add(const inpMAssemblyInstanceSurface&);
    void Add(const QString& instanceName,
        const inpMPartInstanceSurface&);
    void Add(const QString& instanceName,
        const cowMapString2ListInt& faceIdElementIdsMap);
    void Add(const QString& instanceName, const inpMNodeAreaList&);

    inpMPartInstanceSurfaceMap& GetInstance2PartInstanceSurfaceMap() {
        return instance2PartInstanceSurfaceMap;
    }
    const inpMPartInstanceSurfaceMap&
        ConstGetInstance2PartInstanceSurfaceMap() const {
        return instance2PartInstanceSurfaceMap;
    }

    inpMNodeAreaSurface& GetAssemblyNodeAreaSurface() {
        return assemblyNodeAreaSurface;
    }
    const inpMNodeAreaSurface&
        ConstGetAssemblyNodeAreaSurface() const {
        return assemblyNodeAreaSurface;
    }

    void Renumber(const inpMIdMap& elemMap, const inpMIdMap& nodeMap,
        bool inverse = false);
    void Cleanup(const inpMIdMap& elemMap, const inpMIdMap& nodeMap);

    // Following function can only be called after renumbering
    cowMapString2ListInt ConstGetFaceIdElementIdsMap() const;
    inpMNodeAreaList ConstGetNodeAreaList() const;

    void SetInternal(bool internalPar = true) { internal = internalPar; }
    bool IsInternal() const { return internal; }
    bool IsCrossInstanceNodeBasedSurface() const;

    void SetImported() { _imported = true; }
    bool IsImported() const { return _imported; }

private:

    inpMNodeAreaSurface assemblyNodeAreaSurface;//0
    inpMPartInstanceSurfaceMap instance2PartInstanceSurfaceMap;//48,6
    bool internal;// 72
    bool _imported;//73
};

COWMAP_SORTED_ITER_DECL(QString, inpMAssemblyInstanceSurface, inpMAssemblyInstanceSurfaceMap);


#endif
