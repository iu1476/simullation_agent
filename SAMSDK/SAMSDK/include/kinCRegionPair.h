/*   -*- mode: c++ -*-   */
#ifndef kinCRegionPair_h
#define kinCRegionPair_h

// Includes


// Begin local includes
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <clsxo1DArrayList.h>
#include <clsUid.h>
#include <idbUtils.h>


// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;


// Class declaration
class kinCRegionPair 
{
  public:

    kinCRegionPair();
    kinCRegionPair(const rgnCRegion& r1, const rgnCRegion& r2);
    kinCRegionPair(const rgnCRegion& r1, const QString& mi);


    rgnCRegion region1;
    rgnCRegion region2;
    QString matInstName;

    bool operator==(const kinCRegionPair& p) const;
    bool operator!=(const kinCRegionPair& p) const
          {return !(*this==p); }


    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    kinCRegionPair *             DeepCopy() const {
        return (kinCRegionPair*)DDBDeepCopyPtr(this, DynTypeId());
    }

    rgnCRegionList ConstGetContactNodeSets() const;

    // DDB persistence
    kinCRegionPair( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

  private:

    clsUid m_ClsUid;
};


CLSxo1DARRAYLIST_DECL(kinCRegionPair, kinCRegionPairArray);


#endif
