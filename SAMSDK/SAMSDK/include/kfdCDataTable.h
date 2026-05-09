#ifndef kfdCDataTable_h
#define kfdCDataTable_h

// Begin local includes
#include <clsIntCOW.h>
#include <clsUid.h>
#include <clsxo1DArrayList.h>
#include <clsxp1DArrayListDouble.h>
#include <clsxp1DArrayListInt.h>
#include <cow2DArrayDouble.h>
#include <cowCOW.h>
#include <cowIntMultiMapInt.h>
#include <cowListInt.h>
#include <QString>
#include <omiUintTable.h>
#include <typTypeTag.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class kfdCDataTable
{
public:
    // constructor contains pointers for speed
    kfdCDataTable(const QString& _instanceName, int _width,
        const clsxp1DArrayListInt& _domain, const clsxp1DArrayListDouble& _data);
    kfdCDataTable();
    ~kfdCDataTable();
    kfdCDataTable* Copy() const;

    static const char* instanceNameCmd();
    static const char* widthCmd();
    static const char* domainCmd();
    static const char* tableCmd();

    // general methods
    void AssertValid() const;
    void SortTables();
    int GetDomainPos(const int& member) const;
    void GetDomainPos(const int& member, cowListInt&) const;
    int UncheckedGetDomainPos(const int& member) const { return int(inverse_map.ConstGet(member)); }
    const int& GetDomainValue(const int& loc) { return domain[loc]; }
    const double& GetTableValue(int pos)const { return table[pos]; }
    bool IsMember(int member)const { return inverse_map.IsMember(member); }
    void AddDomainValue(int member);
    const clsxp1DArrayListInt& GetDomain() const { return domain; }
    const clsxp1DArrayListDouble& GetTable() const { return table; }

    void SetDomain(const clsxp1DArrayListInt& in);
    void SetTable(const clsxp1DArrayListDouble& in) { table = in; }

    void AddTableValue(double data) { table.Append(data); }

    // class comparison methods
    bool operator==(const kfdCDataTable&) const;
    bool operator!=(const kfdCDataTable&) const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    kfdCDataTable(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;



    QString instanceName; // 8, 1; 16, 2
    int width, height;          // 24, 6; 28, 7height needs SortTables() called to be valid
    clsxp1DArrayListInt domain; // 32
    cowIntMultiMapInt inverse_map; // 80
    clsxp1DArrayListDouble table; // 96
    clsUid m_ClsUid; 
};

COWCOW2_DECL(kfdCDataTable, cowVirtual);
CLSxo1DARRAYLIST_DECL(kfdCDataTable, kfdCDataTableList);

#endif /* kfdCDataTable_h */