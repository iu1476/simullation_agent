#ifndef odmRegionKey_h
#define odmRegionKey_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odmKey.h>
#include <odiCOdmEnum.h>
#include <cowListString.h>

//
// SECTION: Forward declarations
//
class odmRegionKey;
class odmInstance;

//
// SECTION: Class definition
//


///////////////////////////////////////////////////////////////////////////////
class odmRegionKeyRef : public odmKeyRef
{
public:
    odmRegionKeyRef() {}

    /// Destructor
    virtual ~odmRegionKeyRef();

    odmRegionKeyRef(odmRegionKey* rgn)
        : odmKeyRef(reinterpret_cast<odmKey*>(rgn)) {}

    odmRegionKeyRef(const odmRegionKeyRef& ref)
        : odmKeyRef(ref) {}

    const odmRegionKey* ConstRegion() const
    {
        return reinterpret_cast<const odmRegionKey*>(ConstKey());
    }

    odmRegionKey* MutableRegion()
    {
        return reinterpret_cast<odmRegionKey*>(MutableKey());
    }
};


class odmRegionKey : public odmKey
{

public:
    /// Constructors
    odmRegionKey();

    odmRegionKey(
        odmAveragingRegionsEnm type,
        float featureAng,
        const cowListString& userRegionDefintion
    );

    /// Destructor
    virtual ~odmRegionKey();

    odmAveragingRegionsEnm getRegionType() const { return m_regionType; }
    float getFeatureAngle() const { return m_featureAngle; }
    const cowListString& getRegionList() const { return m_userRegionDefintion; }

    bool hasUserDefinedRegions() const 
    {
        return (m_regionType == odm_ELEMENT_SETS 
            || m_regionType == odm_DISPLAY_GROUPS);
    }

    ///Returns a description of the key as a QString
    virtual QString DescribeKey(int level, int shift) const;

public: // Not exported
    /// Copy constructor
    odmRegionKey(const odmRegionKey& copy);

    /// Assignment operator
    odmRegionKey& operator=(const odmRegionKey& rhs);

    bool operator==(const odmRegionKey&) const;
    bool operator!=(const odmRegionKey&) const;
    int operator-(const odmRegionKey& rhs) const;
    int Compare(const odmKey& rhs) const;

protected:
    odmAveragingRegionsEnm m_regionType; // 32, 8
    float m_featureAngle; // 36, 9
    cowListString m_userRegionDefintion; // 40
};

#endif // #ifndef odmRegionKey_h