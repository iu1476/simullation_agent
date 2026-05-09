#ifndef odiKMeshContainerFwd_h
#define odiKMeshContainerFwd_h

class odiKMesh;
template <class Type> struct cowVirtual;
template <class ITEM, class DUP> class cowArrayCOW;
typedef cowArrayCOW<odiKMesh, cowVirtual<odiKMesh> > odiKMeshCOW;

template <class KEY, class ITEM, class COW> class clsMap2Obj;
typedef clsMap2Obj<int, odiKMesh, odiKMeshCOW> odiKMeshContainer;
template <class KEY, class ITEM, class COW> class clsMap2ObjIter;
typedef clsMap2ObjIter<int, odiKMesh, odiKMeshCOW> odiKMeshContainerIT;

#endif