#ifndef odmCsysKey_h
#define odmCsysKey_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <odmKey.h>
#include <odmKeyRef.h>
#include <QString>
#include <dtuDatumEnums.h>

//
// SECTION: Forward declarations
//
class odmVariableRef;

//
// SECTION: Class definition
//

class odmCsysKey : public odmKey
{
public:
    /// Constructors
    odmCsysKey();
    odmCsysKey(QString name,
        dtuDatumCsysType sysType,
        bool isOdb,
        bool isFixed,
        bool noDeformed,
        const odmVariableRef& def_variable);
    /// Destructor
    virtual ~odmCsysKey();

    /// Compare method
    int Compare(const odmKey& rhs) const;
    bool operator==(const odmCsysKey&) const;
    bool operator!=(const odmCsysKey&) const;
    int operator-(const odmCsysKey& rhs) const;

    odmKey* DeepCopy() const;

    ///Sets CSYS name
    void SetCsysName(const QString& name) { m_csysName = name; }

    ///Set CSYS type
    void SetCsysType(dtuDatumCsysType sysType) { m_csysType = sysType; }

    ///Sets CSYS fixed 
    void SetFixed(bool fixed) { m_fixedSystem = fixed; }

    ///Sets CSYS odb flag 
    void SetIsOdbSystem(bool flag) { m_odbSystem = flag; }

    ///Sets NoDeformedFlag 
    void SetNoDeformedFlag(bool flag) { m_noDeformedFlag = flag; }

    ///Returns CSYS name
    const QString& CsysName() const { return m_csysName; }

    ///Returns CSYS type
    dtuDatumCsysType CsysType() const { return m_csysType; }

    ///Returns CSYS fixed or follower
    bool IsFixed() const { return m_fixedSystem; }

    ///Returns CSYS fixed or follower
    bool IsOdbSystem() const { return m_odbSystem; }

    ///Returns CSYS NoDeformed flag
    bool NoDeformedFlag() const { return m_noDeformedFlag; }

    ///Returns true if no datum name is defined
    bool IsNull() const { return m_csysName.isEmpty(); }

    ///Returns a description of the key as a QString
    virtual QString DescribeKey(int level, int shift) const;

private:
    odmCsysKey(const odmCsysKey&);
    odmCsysKey& operator=(const odmCsysKey&);

    QString                  m_csysName;
    dtuDatumCsysType           m_csysType;
    bool                        m_odbSystem;
    bool                        m_fixedSystem;
    bool                        m_noDeformedFlag;
};


class odmCsysKeyRef : public odmKeyRef
{
public:
    odmCsysKeyRef() {}
    virtual ~odmCsysKeyRef();

    odmCsysKeyRef(odmCsysKey* key) :
        odmKeyRef(key) {};

    odmCsysKeyRef(const odmCsysKeyRef& ref)
        : odmKeyRef(ref) {}

    const odmCsysKey* ConstCsysKey() const
    {
        return static_cast<const odmCsysKey*>(ConstKey());
    }

    odmCsysKey* MutableCsysKey()
    {
        return static_cast<odmCsysKey*>(MutableKey());
    }
};

#endif /* odmCsysKey_h */