/*   -*- mode: c++ -*-   */
#ifndef kutRegionContainer_h
#define kutRegionContainer_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: kutRegionContainer.h
//
// Description:  EO container class for EOs containing regions
//

// Includes

// Begin local includes

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition


#include <mdlRepositoryTemplates.h>
#include <rgnCRegionList.h>
#include <clsUid.h>

template <class EOContainerImpl>
class kutRegionContainer : public EOContainerImpl
{

public:
    kutRegionContainer();
    ~kutRegionContainer();

    virtual mdlExtension* Copy() const;

    rgnCRegionList DanglingRegions(const rgnCRegionList& regions) const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // DDB interface
    kutRegionContainer(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    void NewUid();

private:

    static const char* DBClassName();
    clsUid m_ClsUid;
};

#define KUTREGION_EOCONTAINER_DECL(NAMEIMPL,NAME)      \
    typedef kutRegionContainer<NAMEIMPL> NAME;         \
    typedef NAMEIMPL ## IT  NAME ## IT

#define KUTREGION_EOCONTAINER_IMPL(NAMEIMPL,NAME)      \
    template <> typTypeTag                             \
    kutRegionContainer<NAMEIMPL>::TypeId()             \
    {                                                   \
        return TYP_TIX_ ## NAME;                        \
    };                                                  \
    template <> const char *                            \
    kutRegionContainer<NAMEIMPL>::DBClassName()        \
    {                                                   \
        return #NAME;                                   \
    };                                                  \
    template class kutRegionContainer<NAMEIMPL>;

#endif /* kutRegionContainer_h */


