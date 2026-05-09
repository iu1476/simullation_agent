#ifndef odbNodalDofs_h
#define odbNodalDofs_h

// Begin local includes

#include <kprCRetainedDofs.h>
#include <odbExceptions.h>
#include <odbMeshList.h>
#include <odbTypes.h>
// End local includes

// Forward declarations
class ddbAssembly;
COWARRAYCOW_DECL(ddbAssembly);
class odbSet;

// Class definition

class odbNodalDofs 
{
public:
    odbSet         nset() const;
    odbSequenceInt dofs() const;

private:
    kprCRetainedDofs   m_rnd;
    ddbAssemblyCOW     m_asmb;

public: // Undocumented - internal stuff
    odbNodalDofs(const kprCRetainedDofs & rd,
                  const ddbAssemblyCOW & asmb);
};

///////////////////////////////////////////////////////////////////////

class odbSequenceNodalDofs
{
public:
    int size() const;
    bool isEmpty() const;
    odbNodalDofs constGet(int i) const;
    odbNodalDofs operator[](int i) const;

private:
    kprCRetainedDofsList   m_list;
    ddbAssemblyCOW         m_asmb;

public: // Undocumented - internal stuff
    odbSequenceNodalDofs();
    odbSequenceNodalDofs(const kprCRetainedDofsList & rdl,
                          const ddbAssemblyCOW & asmb);
};

///////////////////////////////////////////////////////////////////////

#endif // odbNodalDofs_h
