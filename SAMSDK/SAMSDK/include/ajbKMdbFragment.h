/* -*- mode: c++ -*- */
#ifndef ajbKMdbFragment_h
#define ajbKMdbFragment_h

// Description: This code connects the job interface objects with the mdb
//              interface object.

// Begin Local Includes
#include <basMdbFragment.h>
#include <cowListString.h>

class ajbCJob;
class omuArguments;

class ajbKMdbFragment : public basMdbFragment
{
public:
    ajbKMdbFragment();
    ~ajbKMdbFragment();

    omuPrimitive* Copy() const;
    omuPrimitive* ModelJob(omuArguments&);
    omuPrimitive* CopyModelJob(omuArguments&); // for adaptivity journaling
    omuPrimitive* JobFromInputFile(omuArguments&);
    omuPrimitive* CopyJob(omuArguments&);
    omuPrimitive* GetJobContainer() const;

    static void SetDefaultsFromEnvFile(ajbCJob&);

    omuPrimitive* Adaptivity(omuArguments&);
    omuPrimitive* GetAdaptivityContainer() const;
    omuPrimitive* Coexecution(omuArguments&);
    omuPrimitive* GetCoexecutionContainer() const;

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:
    void ParseOptionalArguments1(omuArguments& args, ajbCJob* job);
    void ParseOptionalArguments2(omuArguments& args, ajbCJob* job);

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];

    omuPrimitive* CopyAdaptivity(omuArguments&);
    omuPrimitive* CopyCoexecution(omuArguments&);
};

#endif  // #ifdef ajbKMdbFragment_h