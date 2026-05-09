/* -*- mode: c++ -*- */
#ifndef sesGVpContext_h
#define sesGVpContext_h

//
// Begin Local Includes
//

#include <omuPrimType.h>
#include <cowMapString2Int.h>
#include <cowMapString2ListInt.h>
#include <sesCVpContext.h>
#include <typTypeTag.h>

//
// Forward Declarations
//


//
// Class definition
//

class sesGVpContext
{
public:

    ///////////////////////////////////////////////////////////////////////
    // Constructor, Destructor
    sesGVpContext();
    ~sesGVpContext() { }


    //
    // Model Name interface
    //
    QString ModelName() const;

    QString CurrentObjPath() const
    {
        return context.currentObjPath;
    }
    QString ModuleName() const
    {
        return moduleName;
    }
    QString CurrentObjByModule() const;

    void SetModuleName(const QString& mn);
    void SetModelName(const QString& mn);

    cowMapString2Int GetLastTypeByModule() const { return lastTypeByModule; }
    cowMapString2ListInt GetValidTypeByModule() const { return validTypeByModule; }
    void SetLastTypeByModule(cowMapString2Int ltm) { lastTypeByModule = ltm; }
    void SetValidTypeByModule(cowMapString2ListInt vtm) { validTypeByModule = vtm; }


    //
    // Object Type Interface
    //
    omuPrimType TypeToDisplay() const;
    omuObjectToDisplayTypeEnm TypeByModule() const;
    bool ValidTypeByModule(omuObjectToDisplayTypeEnm) const;

    //
    // Object Names
    //
    QString PartName() const;
    QString PartPathName() const;
    QString SketchName() const;
    QString SketchPathName() const;
    QString OdbName() const;
    QString OdbPathName() const;
    QString PlotName() const;
    QString DetailPlotName() const;
    QString MdbName() const;
    QString AssemblyPathName() const;

    void SetObject(const sesCVpContext&);
    void SetModuleDisplayTypes(const QString& mn, cowListInt dispTypes);



private:
    QString moduleName; // 0, 0; 8, 1
    QString modelName; // 16, 2; 24, 3
    cowMapString2Int lastTypeByModule; // 32
    cowMapString2ListInt validTypeByModule; // 56
    sesCVpContext context; // 80
    omuObjectToDisplayTypeEnm currType; // 696, 174

};

COWMAP_ITER_DECL(QString, sesGVpContext, sesGVpContextMap)

#endif  // #ifdef sesGVpContext_h