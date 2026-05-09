#ifndef clsSimpleArrayPrim_T
#define clsSimpleArrayPrim_T

#include <clsSimpleArrayPrim.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsTypeTable.h>

template <class V>
clsSimpleArrayPrim<V>::clsSimpleArrayPrim(int columns)
	:	clsPC(), 
		m_Agent(0), 
		m_Cursor(0), 
		m_Columns(columns),
		m_ExternalUid(0),
		m_dirty(false)
{

}

template <class V>
clsSimpleArrayPrim<V>::clsSimpleArrayPrim(const clsSimpleArrayPrim<V>& source)
	:	clsPC(),
		m_Agent(source.m_Agent),
		m_Cursor(source.m_Cursor),
		m_Columns(source.m_Columns),
		m_ExternalUid(0),
		m_dirty(false)
{
	if (m_Agent)
	{
		m_Agent->RefCountInc();
		m_Agent->RegisterPC(this);
	}
}

template <class V>
clsSimpleArrayPrim<V>::clsSimpleArrayPrim(const clsUid& externalUid, int columns)
	:	clsPC(), 
		m_Agent(0), 
		m_Cursor(0), 
		m_Columns(columns), 
		m_ClsUid(externalUid),
		m_ExternalUid(const_cast<clsUid*>(&externalUid)),
		m_dirty(false)
{

}

template <class V>
clsSimpleArrayPrim<V>::clsSimpleArrayPrim(const clsUid& externalUid, const clsSimpleArrayPrim<V>& source)
	:	clsPC(),
		m_Agent(source.m_Agent),
		m_Cursor(source.m_Cursor),
		m_Columns(source.m_Columns),
		m_ClsUid(externalUid),
		m_ExternalUid(const_cast<clsUid*>(&externalUid)),
		m_dirty(false)
{
	if (m_Agent)
	{
		m_Agent->RefCountInc();
		m_Agent->RegisterPC(this);
	}
}

template <class V>
clsSimpleArrayPrim<V>::clsSimpleArrayPrim(const clsReadVisitor& rv, clsUid* externalUid)
	:	clsPC(), 
		m_Agent(rv.MakeAgent(m_Agent)),
		m_Cursor(0),
		m_Columns(m_Agent->Columns()),
		m_ClsUid(rv.GetUid()),
		m_ExternalUid(externalUid),
		m_dirty(false)
{
	m_Agent->RefCountInc();
	m_Agent->RegisterPC(this);
}

template <class V>
clsSimpleArrayPrim<V>::~clsSimpleArrayPrim()
{
	if (m_Agent)
	{
		m_Agent->RefCountDec();

		if (!m_Agent->GetRefCount())
		{
			if (!m_Agent->ReadOnly() && m_dirty)
				m_Agent->Flush();

			delete m_Agent;
		}
	}

	Unlink();

	if (m_ExternalUid)
		*m_ExternalUid = m_ClsUid;
}

template <class V>
clsSimpleArrayPrim<V>& clsSimpleArrayPrim<V>::operator=(const clsSimpleArrayPrim<V>& source)
{
	if (this != &source)
	{
		Unlink();
		if (m_Agent)
		{
			m_Agent->RefCountDec();

			if (!m_Agent->GetRefCount())
			{
				Flush();
				delete m_Agent;
			}
		}

		m_Agent = source.m_Agent;
		m_Cursor = source.m_Cursor;
		m_Columns = source.m_Columns;
		m_ClsUid = source.m_ClsUid;
		m_ExternalUid = source.m_ExternalUid;

		if (m_Agent)
		{
			m_Agent->RefCountInc();
			m_Agent->RegisterPC(this);
		}
	}

	return *this;
}

template <class V>
void clsSimpleArrayPrim<V>::DBWrite(const clsWriteVisitor& wv) const
{
	if (wv.StartWrite(TYP_TIX_clsList, m_ClsUid))
	{
		V flag;
		clsCollectionType type = clsCollectionTypeFix(cls_ColListPrimT, &flag);
		wv.CheckCollectionType(type);
		if (!m_Agent)
		{
			const_cast<clsSimpleArrayPrim<V>*>(this)->m_Agent = wv.MakeAgent(m_Agent, m_Columns);
			m_Agent->RefCountInc();
			m_Agent->RegisterPC(const_cast<clsSimpleArrayPrim<V>*>(this));
			Flush();
		}
	}
}

template <class V>
typTypeTag clsSimpleArrayPrim<V>::DynTypeId() const
{
	return clsSimpleArrayPrim<V>::TypeId();
}

template <class V>
typTypeTag clsSimpleArrayPrim<V>::TypeId()
{
	return TYP_TIX_clsList;
}

template <class V>
void* clsSimpleArrayPrim<V>::Ctor(clsReadVisitor& rv)
{
	return new clsSimpleArrayPrim<V>(rv);
}

template <class V>
void clsSimpleArrayPrim<V>::Flush(void) const
{
	if (m_Agent)
	{
		if (!m_Agent->ReadOnly())
			m_Agent->Flush();
	}
}

template <class V>
void clsSimpleArrayPrim<V>::Detach()
{
	if (m_Agent)
	{
		m_Agent->RefCountDec();
		if (!m_Agent->GetRefCount())
		{
			Flush();
			delete m_Agent;
			m_ClsUid.NewUid();
		}
		m_Agent = 0;
	}
	Unlink();
}

template <class V>
bool clsSimpleArrayPrim<V>::Snap(void) const
{
	if (m_Agent)
		return m_Agent->Snap();
	else
		return 0;
}

template <class V>
void clsSimpleArrayPrim<V>::Seek(int pos)
{
	int size = 0;

	if (pos < 0)
		pos = 0;

	if (m_Agent)
		size = m_Agent->Size();

	if (pos > size)
		pos = size;

	m_Cursor = pos;
}

template <class V>
int clsSimpleArrayPrim<V>::Size() const
{
	if (m_Agent)
		return m_Agent->Size();
	else
		return 0;
}

template <class V>
void clsSimpleArrayPrim<V>::Write(const V* data, int len)
{
	if (!m_Agent)
	{
		// todo, print infomation
		return;
	}

	if (len > 0)
	{
		m_Agent->Store(m_Cursor, len, data);
		m_Cursor += len;
		m_dirty = true;
	}
}

template <class V>
int clsSimpleArrayPrim<V>::Read(V* data, int len)
{
	if (!m_Agent)
	{
		// todo, print infomation
		return 0;
	}

	if (len <= 0)
		return 0;

	int result = m_Agent->Fetch(m_Cursor, len, data);

	m_Cursor += result;

	return result;
}

#endif
