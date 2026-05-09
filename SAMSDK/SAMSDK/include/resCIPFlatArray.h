#ifndef resCIPFlatArray_h
#define resCIPFlatArray_h

// Begin local includes
#include <resHolder.h>

#include <clsTypeTable.h>
#include <clsReadVisitor.h>
#include <clsReadListPrim.h>
#include <clsWriteVisitor.h>
#include <clsWriteListPrim.h>
#include <clsUid.h>

// End local includes

#define CLS_READ_CIPFlatArray(VISITOR,TYPE,MEMBER) resCIPFlatArray<TYPE>::Load(clsReadVisitor(VISITOR, #MEMBER))
#define CLS_WRITE_CIPFlatArray(VISITOR,TYPE,MEMBER,COLLECTION) resCIPFlatArray<TYPE>::Dump(COLLECTION,clsWriteVisitor(VISITOR,#MEMBER))
#define CLS_ATTR_CIPFlatArray(MEMBER) AddAttribute(#MEMBER,cls_CollectionT)

#define CLS_READ_CIPFlatArray_I(VISITOR,TYPE,MEMBER) resCIPFlatArray<TYPE>::Load(clsReadVisitor(VISITOR, clsFieldHandle(#MEMBER, e_ ## MEMBER)))
#define CLS_WRITE_CIPFlatArray_I(VISITOR,TYPE,MEMBER,COLLECTION) resCIPFlatArray<TYPE>::Dump(COLLECTION,clsWriteVisitor(VISITOR,clsFieldHandle(#MEMBER, e_ ## MEMBER)))
#define CLS_ATTR_CIPFlatArray_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER, e_ ## MEMBER),cls_CollectionT)

template <class Item> class resCIPFlatArray
{
public:
    static resHolder<Item> Load(const clsReadVisitor& rv);
    static void Dump(const resHolder<Item>& col, const clsWriteVisitor& wv);
};

#endif
