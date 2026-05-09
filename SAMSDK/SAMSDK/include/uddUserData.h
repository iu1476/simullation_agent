/* -*- mode: c++ -*- */
#ifndef uddUserData_h
#define uddUserData_h

// Begin local includes
#include <cowMap.h>
#include <uddUserXYDataContainer.h>
#include <ddrUserData.h>
#include <uddUserDataShortcut.h>
#include <clsUid.h>
#include <typTypeTag.h>
#include <annCAnnotationContainer.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Forward declarations
class uddUserData : public ddrUserData
{
public:
     uddUserData();
     ~uddUserData();

//     bool operator==(const uddUserData&) const;
//     bool operator!=(const uddUserData&) const;

     uddUserXYData& userXYData( const QString& userXYDataName);
     const uddUserXYData& constUserXYData( const QString& userXYDataName ) const;
     uddUserXYDataContainer& userXYDatas() { return userXYDataMap; }
     const uddUserXYDataContainer& constUserXYDatas() const { return userXYDataMap; }

     annCAnnotationContainer& annotations() { return annotationContainer; }
     const annCAnnotationContainer& constAnnotations() const { return annotationContainer; }
     
     void UserXYData( const QString& xyDataName );

     QString name() const { return userDataName; }

     virtual ddrUserData* Copy() const;

     // For dynamic casting only
     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

public: // Database interface
    uddUserData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


private:
    QString userDataName; // 16
    uddUserXYDataContainer userXYDataMap; // 32
    annCAnnotationContainer annotationContainer; // 168
    clsUid m_ClsUid; // 224
};

#endif