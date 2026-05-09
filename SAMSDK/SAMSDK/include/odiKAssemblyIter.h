/* -*- mode: c++ -*- */
#ifndef odiKAssemblyIter_h
#define odiKAssemblyIter_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odiKAssembly.h>
#include <g3dXForm.h>

//
//
//

class odiKAssemblyIter
{
public:
    odiKAssemblyIter(
        const odiKAssembly& assembly,
        const g3dXForm& assemblyXForm = g3dXForm());
    ~odiKAssemblyIter();

    void First();
    void Next(int processingFirst = 0);

    bool IsDone();

    const odiKPartInstance& CurrentPartInstance() const;

    odiKBaseInstanceShortcut CurrentPartInstanceShortcut() const;

    g3dXForm CurrentXForm() const;

private:
    const odiKAssembly& assembly; // 0, 
    const g3dXForm assemblyXForm; // 8, 1
    odiKInstanceContainerIT* instIter; // 72, 9
    odiKAssemblyIter* subAsmIter; // 80, 10
    const odiKBaseInstance* currentBaseInstance; // 88, 11
    g3dXForm currentXForm; // 96
};

#endif // #ifndef odiKAssemblyIter_h