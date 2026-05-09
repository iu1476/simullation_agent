#ifndef odiKAssemblyContainerFwd_h
#define odiKAssemblyContainerFwd_h

class odiKAssembly;
class QString;
template <class Type> struct cowVirtual;
typedef cowVirtual<odiKAssembly> odiKAssemblyDup;
template <class T, class DUP> class cowArrayCOW;
typedef cowArrayCOW<odiKAssembly, odiKAssemblyDup> odiKAssemblyCOW;
template <class KEY, class ITEM, class COW> class clsMap2Obj;
typedef clsMap2Obj<QString, odiKAssembly, odiKAssemblyCOW> odiKAssemblyContainer;

#endif
