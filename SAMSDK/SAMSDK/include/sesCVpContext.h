/* -*- mode: c++ -*- */
#ifndef sesCVpContext_h
#define sesCVpContext_h

//
// Begin Local Includes
//

#include <cowListString.h>
#include <cowMapString2ListString.h>
#include <cowListInt.h>
#include <omuShortcut.h>
#include <omuPrimType.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <sesCAttribColorMapCTX.h>

//
// Forward Declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Class definition
//

class sesCVpContext
{
    friend class sesGVpContext;

public:
    ///////////////////////////////////////////////////////////////////////
    // Constructor, Destructor
    sesCVpContext();
    sesCVpContext(const sesCVpContext& other);
    ~sesCVpContext();

    //
    // Model Name interface
    //
    QString ModelName() const { return modelName; }

    //
    // Object Type Interface
    //
    omuPrimType TypeToDisplay() const;

    static omuPrimType TypeOfObject(const QString&);
    QString ObjectName() const;
    QString PartName() const;
    QString XYPlotName() const;
    QString OdbName() const;

    //
    //
    //

    void SetModelName(const  QString& mn, bool reset = true);
    void ReplaceMdb(const  cowListString& models);
    void RemoveModelName(const QString& mn);
    void RenameModelName(const QString& oldmn, const QString& newmn);
    //
    // Primary object path use shortcut in kernel and string in gui
    //

    void SetPrimaryObject(const omuShortcut& nm);
    void SetPrimaryObjectPath(const QString& nm);
    const omuShortcut& GetPrimaryObject() const { return primObj; }
    QString GetPrimaryObjectPath() const;

    //  method used to set name before shipping to gui
    void SetObjNameFromShortcut();

    // Equality
    bool operator==(const sesCVpContext&) const;
    bool MapEqual(const cowMapString2ListString&) const;

    bool DeletePart(const QString& part, const QString& model);
    bool CloseOdb(const QString& odb);
    bool RemoveXYPlot(const QString& plot);
    bool RenamePart(const QString& oldKey, const QString& newKey, const QString& model);

    sesCAttribColorMapCTXTree* GetColorMappings();
    const sesCAttribColorMapCTXTree* GetColorMappings() const;

    int NumAttribColorMaps() const { return ctxTypes.Length(); }
    cowListString GetAttribColorMapKeys() const { return kwdTypes; }

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();


private:
    omuShortcut primObj; // 8, 1
    cowMapString2ListString objByModelMap; // 32
    QString modelName; // 56, 7; 64, 8
    QString currentObjPath; // 72, 9; 80, 10
    sesCAttribColorMapCTXTree attribColorMaps; // 88
    cowListInt ctxTypes; // 512
    cowListInt ctxColors; // 544
    cowListString kwdTypes; // 576

    void CreateColorMappings();
    // utility method to recalculate obj path
    void ResetObjectPath();

public:

    // Messaging/Database interface
    sesCVpContext(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid; // 608
};

COWMAP_ITER_DECL(QString, sesCVpContext, sesCVpContextMap)

// The following declaration is for an additional cow list since we chose
// to use the cowKeys and cowValues methods in a class template rather then
// as function templates.
COWLIST_DECL(sesCVpContext, sesCListVpContext);

#endif  // #ifdef sesCVpContext_h