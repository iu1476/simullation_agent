/* -*- Mode: c++ -*- */
#ifndef odiKAssemblySetIter_h
#define odiKAssemblySetIter_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odiKAssembly.h>

//
//
//

class odiKAssemblySetIter
{
public:
    odiKAssemblySetIter(
        const odiKAssembly& _assembly,
        const QString& _assemblyFullName = QString());

    virtual ~odiKAssemblySetIter();

    void First();
    void Next();

    bool IsDone();

    const rgnCSetData& CurrentSetData() const;

    QString CurrentSetFullName() const;

    QString CurrentBaseInstanceName() const;

protected:
    virtual bool IsCurrentSetActive() const;
    virtual odiKAssemblySetIter* ConstructSubAssmIter(
        const odiKAssembly& nestedAssembly,
        const QString& newAssemblyFullName);

    const rgnCSetDataList* currentSetDataList; // 8, 1
    int currentSetListIdx; // 16, 4

    const odiKAssembly& assembly; // 24, 3
    odiKInstanceContainerIT* instIter; // 32, 4
    odiKAssemblySetIter* subAsmIter; // 40, 5
    const odiKBaseInstance* currentBaseInstance; // 48, 6

    QString assemblyFullName; // 56, 7; 64, 8
};

#endif // #ifndef odiKAssemblySetIter_h