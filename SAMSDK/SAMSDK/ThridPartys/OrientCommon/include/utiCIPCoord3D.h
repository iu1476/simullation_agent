#ifndef utiCIPCoord3D_h
#define utiCIPCoord3D_h


// Begin local includes

#include <clsTypeTable.h>

#include <clsReadVisitor.h>
#include <clsReadListPrim.h>

#include <clsWriteVisitor.h>
#include <clsWriteListPrim.h>

#include <clsUid.h>

#define CLS_READ_CIPCoord3D(VISITOR,TYPE,MEMBER) utiCIPCoord3D<TYPE>::Load(clsReadVisitor(VISITOR, #MEMBER))
#define CLS_WRITE_CIPCoord3D(VISITOR,TYPE,MEMBER,COLLECTION) utiCIPCoord3D<TYPE>::Dump(COLLECTION,clsWriteVisitor(VISITOR,#MEMBER))
#define CLS_ATTR_CIPCoord3D(MEMBER) AddAttribute(#MEMBER,cls_CollectionT)

template <class Item> class utiCIPCoord3D
{
public:
    static Item* Load(const clsReadVisitor& rv);

    static void Dump(const Item* col, const clsWriteVisitor& wv);
};

#endif