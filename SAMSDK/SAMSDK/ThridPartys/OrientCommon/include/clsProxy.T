// -*- Mode: C++ -*-
#ifndef clsProxy_T
#define clsProxy_T

#include <clsWriteVisitor.h>

#include <clsProxy.h>
#include <clsAgentProxy.h>
template<class COW>
const COW& clsProxy<COW>::ConstGet() const
{
	return const_cast<clsProxy<COW>*>(this)->Get();
}

template<class COW>
COW& clsProxy<COW>::Get()
{
	if (!m_agent.HasValue())
		return m_cow;

	clsIntCOW data = m_agent.ConstGet().Load();

	m_cow = *reinterpret_cast<COW*>(&data);

	m_agent = 0;

	return m_cow;
}

template<class COW>
bool clsProxy<COW>::HasValue() const
{
	if (!m_cow.HasValue())
	{
		if (!m_agent.HasValue() || !m_agent.ConstGet().HasValue())
			return false;
	}
	return true;
}

// Returns true if the referred object has been loaded from the database.
template<class COW>
bool clsProxy<COW>::IsLoaded() const
{
	if (!m_agent.HasValue() || m_agent.ConstGet().IsLoaded())
		return true;

	return false;
}

template<class COW>
void clsProxy<COW>::DBWrite(const clsWriteVisitor& parentWv, const clsFieldHandle& fieldHandle) const
{
	if (m_cow.HasValue() || m_agent.HasValue() && m_agent.ConstGet().HasValue())
	{
		clsAgentProxy* source = m_agent.GetPtr();
		if (!source || !source->IsLoaded() || !parentWv.CopyBranch(source, fieldHandle))
		{
			const COW& cow = clsProxy<COW>::ConstGet();
			clsWriteVisitor wv(parentWv, fieldHandle, reinterpret_cast<const clsIntCOW*>(&cow), 0);
			wv.StartSharedPtrOutput();
			cow.ConstGet().DBWrite(wv);
			return;
		}
	}

	parentWv.WriteNullObj(fieldHandle);
}

#endif