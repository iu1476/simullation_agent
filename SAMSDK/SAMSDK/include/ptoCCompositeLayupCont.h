/*   -*- mode: c++ -*-   */
#ifndef ptoCCompositeLayupContainer_h
#define ptoCCompositeLayupContainer_h

// Includes

// Begin local includes
#include <mdlMapString2ObjCow.h>
#include <ptoCCompositeLayup.h>

MDLMAP_STRING_2_OBJ_COW_DECL(ptoCCompositeLayup, ptoCCompositeLayupContainerBase);

class ptoCCompositeLayupContainer : public ptoCCompositeLayupContainerBase
{
public:
    ptoCCompositeLayupContainer() {};
    ~ptoCCompositeLayupContainer() {};

    void RewireRegionOwner(const QString&);

    // Used to read/write as a plain Map collection
    ptoCCompositeLayupContainer(const clsReadVisitor& rv, bool wrapped)
        :   ptoCCompositeLayupContainerBase(rv, wrapped)
    {

    }

    void DBWrite(const clsWriteVisitor& wv, bool wrapped) const
    {
        ptoCCompositeLayupContainerBase::DBWrite(wv, wrapped);
    }
};

#endif /* ptoCCompositeLayupContainer_h */
