#ifndef mdlExtensionWrapper_T
#define mdlExtensionWrapper_T

#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsClassRegistrar.h>
#include <clsClassMetadata.h>

#include <mdlExtensionWrapper.h>

template <class Value>
mdlExtensionWrapper<Value>::mdlExtensionWrapper(const Value& val)
	:	extension(val)
{
	// do nothing
}

template <class Value>
mdlExtensionWrapper<Value>::~mdlExtensionWrapper()
{
	// do nothing
}

template <class Value>
mdlExtension* mdlExtensionWrapper<Value>::Copy() const
{
	return new mdlExtensionWrapper<Value>(*this);
}

template <class Value>
void mdlExtensionWrapper<Value>::NewUid()
{
	m_ClsUid.NewUid();
	mdlExtension::NewUid();
}

template <class Value>
mdlExtension& mdlExtensionWrapper<Value>::GetValue()
{
	return extension;
}

template <class Value>
const mdlExtension& mdlExtensionWrapper<Value>::ConstGetValue() const
{
	return extension;
}

template <class Value>
void* mdlExtensionWrapper<Value>::Ctor(clsReadVisitor& rv)
{
	return new mdlExtensionWrapper<Value>(rv);
}

#endif