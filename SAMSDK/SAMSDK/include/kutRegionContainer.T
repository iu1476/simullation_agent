#ifndef kutRegionContainer_T
#define kutRegionContainer_T

#include <kutRegionContainer.h>
#include <mdlRepositoryTemplates.T>

template <class EOContainerImpl>
kutRegionContainer<EOContainerImpl>::kutRegionContainer()
	: EOContainerImpl()
{

}

template <class EOContainerImpl>
kutRegionContainer<EOContainerImpl>::~kutRegionContainer()
{

}

template <class EOContainerImpl>
mdlExtension* kutRegionContainer<EOContainerImpl>::Copy() const
{
	return new kutRegionContainer<EOContainerImpl>(*this);
}

template <class EOContainerImpl>
rgnCRegionList kutRegionContainer<EOContainerImpl>::DanglingRegions(const rgnCRegionList& regions) const
{
	// todo
	rgnCRegionList list;
	return list;
}

template <class EOContainerImpl>
typTypeTag kutRegionContainer<EOContainerImpl>::DynTypeId() const
{
	return kutRegionContainer<EOContainerImpl>::TypeId();
}

template <class EOContainerImpl>
kutRegionContainer<EOContainerImpl>::kutRegionContainer(const clsReadVisitor& rv)
	:	EOContainerImpl(CLS_READ_BASE(rv)),
		m_ClsUid(rv.GetUid())
{

}

template <class EOContainerImpl>
void kutRegionContainer<EOContainerImpl>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_BASE(wv, EOContainerImpl);
}

template <class EOContainerImpl>
void kutRegionContainer<EOContainerImpl>::InitializeMetadata(clsClassRegistrar& reg)
{
	clsClassMetadata* md = new clsTypeAdapter<kutRegionContainer<EOContainerImpl> >(kutRegionContainer<EOContainerImpl>::DBClassName(), 800, EOContainerImpl::TypeId());
	reg.AddClassMD(md);
}

template <class EOContainerImpl>
void kutRegionContainer<EOContainerImpl>::NewUid()
{
	m_ClsUid.NewUid();
	EOContainerImpl::NewUid();
}
#endif