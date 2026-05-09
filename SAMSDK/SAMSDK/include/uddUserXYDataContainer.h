/* -*- mode: c++ -*- */
#ifndef uddUserXYDataContainer_h
#define uddUserXYDataContainer_h

// Begin local includes
#include <uddUserXYData.h>
#include <clsMap2Obj.h>
#include <clsUid.h>
#include <clsxpListString.h>

CLSMAP2OBJ_ITER_DECL(QString, uddUserXYData, uddUserXYDataMap);

#define CLS_ATTR_uddUserXYDataMap(MEMBER) CLS_ATTR_MAPSTRING2OBJ(MEMBER, uddUserXYDataMap)
#define CLS_ATTR_uddUserXYDataMap_I(MEMBER) CLS_ATTR_MAPSTRING2OBJ_I(MEMBER, uddUserXYDataMap)

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class uddUserXYDataContainer
{
     friend class uddUserXYDataContainerIT;
public:
     uddUserXYDataContainer();
     ~uddUserXYDataContainer();

//     bool Remove( const QString& );
     bool InsertAfter( const QString&, const QString&,
		       const uddUserXYData&);
     bool IsMember(const QString&) const;
     bool IsEmpty() const;
//     void Clear();
     int Size() const;

     uddUserXYData& Get( const QString& );
     const uddUserXYData& ConstGet( const QString& ) const;
     
     void Append( const QString&, const uddUserXYData& );

     cowListString Keys() const { return order; }

public: // Database interface
    uddUserXYDataContainer(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    void Flush() const { map.Flush(); }
    void Release(const QString& key ) const { map.Release(key); }
    void Release() const { map.Release(); }

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


private:
     clsxpListString order; // 8
     uddUserXYDataMap map; // 48
     clsUid m_ClsUid; // 128
};


// Iterator
class uddUserXYDataContainerIT
{
public:
     uddUserXYDataContainerIT(const uddUserXYDataContainer& userXYDatacont);
     
     void First() { iter.First(); }
     void Next() {iter.Next(); }
     bool IsDone() { return iter.IsDone(); }
     QString CurrentKey() const { return iter.CurrentItem(); }
     const uddUserXYData& CurrentValue() const { return userXYDatas.ConstGet(iter.CurrentItem()); }

private:
     const uddUserXYDataMap& userXYDatas;
     cowListStringIT iter;
};

#endif // #ifndef uddUserXYDataContainer_h
