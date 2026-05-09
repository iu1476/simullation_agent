/* -*- mode: c++ -*- */
#ifndef basModelIntObj_h
#define basModelIntObj_h

//
// Begin Local Includes
//
#include <omuExtendableIntObj.h>
#include <basNewModelShortcut.h>
//
// Class definition
//

class basModelIntObj : public omuExtendableIntObj<basModelIntObj>
{
    friend class omuExtendableIntObj<basModelIntObj>;
public:
    // Constructors, Destructor

    basModelIntObj(const basNewModelShortcut &sc, const QString &_path,
                    const QString &_name);
    ~basModelIntObj();

    static void RegisterRepository();

    QString ModelName() const { return modelShortcut.Name(); }
    const omuShortcut &BaseShortcut() const { return modelShortcut;}

    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    // Member function
    omuPrimitive *GetLastChangedCount() const;
    omuPrimitive *GetKeywordBlock() const;
    omuPrimitive *GetDescription() const;
    omuPrimitive *GetSolverVersion() const;
    omuPrimitive *GetAbsoluteZero() const;
    omuPrimitive *GetStefanBoltzmann() const;
    omuPrimitive *GetUniversalGas() const;
    omuPrimitive *GetWaveFormulation() const;
    omuPrimitive *GetModelType() const;
    omuPrimitive *GetRestartJob() const;
    omuPrimitive *GetRestartStep() const;
    omuPrimitive *GetRestartIncrement() const;
    omuPrimitive *GetEndRestartStep() const;
    omuPrimitive *GetGlobalJob() const;
    omuPrimitive *GetShellToSolid() const;
    omuPrimitive *Name () const;

    virtual omuPrimitive  *Copy () const;

protected:
    basModelIntObj& operator=(const basModelIntObj &);

private:
    QString path;
    QString modelName;
    basNewModelShortcut modelShortcut;
};

#endif  // #ifdef bas_ModelIntObj_h
