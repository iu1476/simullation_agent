/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: odaOdbIntObj.h
// 
// Description:
//
//

#ifndef odaOdbIntObj_h
#define odaOdbIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
#include <odbOdb.h>
#include <omuExtendableIntObj.h>
#include <odaOdbShortcut.h>
//
// SECTION: Forward declarations 
//

//
// SECTION: Class definition
//

class odaOdbIntObj : public omuExtendableIntObj<odaOdbIntObj>
{
    friend class omuExtendableIntObj<odaOdbIntObj>;
public:
    odaOdbIntObj(odbOdb& odb, odaShortcut::rootEnm);
    odaOdbIntObj(const odaOdbIntObj& copy);
    ~odaOdbIntObj();

    // used for dynamic typing.
    static const char* TypeName();
    omuPrimitive* Close(omuArguments& args);

    // Methods on object

    omuPrimitive* SaveOdb(omuArguments& args);

    omuPrimitive* Export2Vtk(omuArguments& args);

    omuPrimitive* ConstructStep(omuArguments& args);
    omuPrimitive* ConstructUserData(omuArguments& args);
    omuPrimitive* ConstructPart(omuArguments& args);
    omuPrimitive* ConstructSectionCategory(omuArguments& args);
    /*
    omuPrimitive* ConstructAveragingRegion(omuArguments& args);
    omuPrimitive* ConstructHistoryPoint(omuArguments& args);
    omuPrimitive* GetFrame(omuArguments& args);
    omuPrimitive* Update(omuArguments& args);
    omuPrimitive* Close(omuArguments& args);
    omuPrimitive* IsTracerDefined(omuArguments& args);
    omuPrimitive* IsCalculatorRequired(omuArguments& args);
    */

    //add 
    omuPrimitive* GetXYPlot(omuArguments&);
    // Member access methoda
    omuPrimitive* GetName();
    omuPrimitive* GetReadOnly();
    omuPrimitive* GetReadInternalSets();
    omuPrimitive* GetAnaTitle();
    omuPrimitive* GetPath();
    omuPrimitive* GetDescription();
    omuPrimitive* GetStep();
    /*
    omuPrimitive* GetUserData();
    omuPrimitive* GetCustomData();
    */
    omuPrimitive* GetPart();
    omuPrimitive* GetRootAssembly();
    omuPrimitive* GetSectionCat();
    /* todo
    omuPrimitive* GetAveragingRegion();
    omuPrimitive* GetHistoryPoint();
    omuPrimitive* GetJobData();
    omuPrimitive* GetSectorDefinition();
    omuPrimitive* GetDiagnosticData();
    omuPrimitive* GetIntReadOnly();
    omuPrimitive* GetIsClosed();
    */

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    virtual QString CommandPath(const QString& path, const QString& methodName, omuArguments& args) const;

    odbOdb& odb() const;

    const omuShortcut &BaseShortcut() const { return shortcut;}

private:
    odaOdbIntObj();
    odaOdbShortcut shortcut; // 584, 73
};

#endif  // #ifdef odaOdbIntObj_h