#ifndef odiKPartContainerFwd_h
#define odiKPartContainerFwd_h

class odiKPart;
class QString;
template <class Type> struct cowVirtual;
template <class ITEM, class DUP> class cowArrayCOW;
typedef cowArrayCOW<odiKPart, cowVirtual<odiKPart> > odiKPartCOW;

template <class KEY, class ITEM, class COW> class clsMap2Obj;
typedef clsMap2Obj<QString, odiKPart, odiKPartCOW> odiKPartContainer;
template <class KEY, class ITEM, class COW> class clsMap2ObjIter;
typedef clsMap2ObjIter<QString, odiKPart, odiKPartCOW> odiKPartContainerIT;

#endif
