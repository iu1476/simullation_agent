#ifndef clsArrayPrim_T
#define clsArrayPrim_T

#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsTypeTable.h>

#include <cowList.T>
#include <clsPTrie.T>
#include <clsArrayPrim.h>

#include <nexAssertException.h>
#include <nexTextException.h>

template <class V>
clsArrayPrimBuffer<V>::clsArrayPrimBuffer(const clsArrayPrimBuffer<V>& source)
	:	m_Impl(source.m_Impl)
{
	++m_Impl->m_RefCount;
}

template <class V>
clsArrayPrimBuffer<V>& clsArrayPrimBuffer<V>::operator=(const clsArrayPrimBuffer<V>& source)
{
	if (this != &source)
	{
		if (!--m_Impl->m_RefCount)
			delete m_Impl;

		m_Impl = source.m_Impl;

		if (!m_Impl)
			exit(0);

		++m_Impl->m_RefCount;
	}

	return *this;
}

template <class V>
clsArrayPrimBuffer<V>::~clsArrayPrimBuffer()
{
	if (!--m_Impl->m_RefCount)
	{
		delete m_Impl;
		m_Impl = 0;
	}
}

template <class V>
clsArrayPrim<V>::clsArrayPrim()
	:	clsPC(),
		m_Map(new clsPTrie<int, clsArrayPrimBuffer<V>, 1>()),
		m_Agent(0),
		m_Size(0),
		m_ClsUid(clsUid::AllocateUid())
{
	// do nothing
}

template <class V>
clsArrayPrim<V>::clsArrayPrim(const clsArrayPrim<V>& source)
	:	clsPC(),
		m_Map(source.m_Map),
		m_Agent(source.m_Agent),
		m_Size(source.m_Size),
		m_ClsUid(source.m_ClsUid)
{
	if (m_Agent)
	{
		m_Agent->RefCountInc();
		m_Agent->RegisterPC(this);
	}
}

template <class V>
clsArrayPrim<V>::clsArrayPrim(const clsReadVisitor& rv)
	:	clsPC(),
		m_Map(new clsPTrie<int, clsArrayPrimBuffer<V>, 1>()),
		m_Agent(rv.MakeAgent(m_Agent)),
		m_Size(m_Agent->Size()),
		m_ClsUid(rv.GetUid())
{
	m_Agent->RefCountInc();
	m_Agent->RegisterPC(this);
}

template <class V>
clsArrayPrim<V>::~clsArrayPrim()
{
	if (m_Agent)
	{
		m_Agent->RefCountDec();
		if (!m_Agent->GetRefCount())
		{
			Flush();
			delete m_Agent;
		}
	}

	Unlink();
}

template <class V>
clsArrayPrim<V>& clsArrayPrim<V>::operator=(const clsArrayPrim<V>& source)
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

		m_Map = source.m_Map;
		m_Agent = source.m_Agent;
		m_Size = source.m_Size;
		m_ClsUid = source.m_ClsUid;

		if (m_Agent)
		{
			m_Agent->RefCountInc();
			m_Agent->RegisterPC(this);
		}

	}

	return *this;
}

template <class V>
void clsArrayPrim<V>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	V* flag = 0;
	wv.CheckCollectionType(clsCollectionTypeFix(cls_ColListPrimT, flag));
	DBWriteBody(wv);
}

template <class V>
void clsArrayPrim<V>::DBWriteBody(const clsWriteVisitor& wv) const
{
	if (!m_Agent)
	{
		clsAgentListPrim<V>* agent = wv.MakeAgent(m_Agent);
		const_cast<clsArrayPrim<V>*>(this)->m_Agent = agent;
		agent->RefCountInc();
		agent->RegisterPC(const_cast<clsArrayPrim<V>*>(this));
		int agentSize = agent->Size();
		if (m_Size > 0)
		{
			if (agentSize < 0)
			{
				SAM_THROW(nexAssertException("cls_ListObj::DBWrite: Index conflicts(s) in list."));
				const_cast<clsArrayPrim<V>*>(this)->Prune(m_Size);
			}
			else
			{
				const_cast<clsArrayPrim<V>*>(this)->m_Size = agentSize;
			}
		}

		Flush();
	}
}

template <class V>
typTypeTag clsArrayPrim<V>::DynTypeId() const
{
	return TYP_TIX_clsList;
}

template <class V>
typTypeTag clsArrayPrim<V>::TypeId()
{
	return TYP_TIX_clsList;
}

template <class V>
void* clsArrayPrim<V>::Ctor(clsReadVisitor& rv)
{
	return new clsArrayPrim<V>(rv);
}

template <class V>
void clsArrayPrim<V>::Flush() const
{
	if (m_Agent  && !m_Agent->ReadOnly())
	{
		if (m_Map.HasValue())
		{
			clsPTrieIter<int, clsArrayPrimBuffer<V>, 1> iter(m_Map.ConstGet());
			iter.First();
			while (!iter.IsDone())
			{

				m_Agent->Store(iter.CurrentKey(), 2048, iter.CurrentValue().ConstDataPtr());
				iter.Next();
			}
		}
		const_cast<clsArrayPrim<V>*>(this)->m_Agent->Flush();
	}
}

template <class V>
void clsArrayPrim<V>::Detach()
{
	// todo
}

template <class V>
int clsArrayPrim<V>::Snap(void) const
{
	if (!m_Agent || !m_Agent->Snap())
		return 0;

	const_cast<clsArrayPrim<V>*>(this)->m_Size = m_Agent->Size();

	Release();

	return 1;
}

template <class V>
int clsArrayPrim<V>::Size() const
{
	return m_Size;
}

template <class V>
void clsArrayPrim<V>::SetLength(int length)
{
	m_Size = length;
}

template <class V>
void clsArrayPrim<V>::Append(const V& item)
{
	clsArrayPrimBuffer<V>* buffer = GetBuffer(m_Size);
	if (buffer != NULL)
	{
		*(buffer->DataPtr() + (m_Size & 2047)) = item;
		buffer->MarkDirty();
		++m_Size;
	}
}

template <class V>
void clsArrayPrim<V>::AppendBlock(const V* data, int len)
{
	if (!m_Agent)
	{
		// todo
	}

	Flush();

	m_Agent->Store(m_Size, len, data);

	Flush();

	m_Size += len;
}

template <class V>
const V& clsArrayPrim<V>::ConstGet(int index) const
{
	clsArrayPrimBuffer<V>* buffer = const_cast<clsArrayPrim<V>*>(this)->GetBuffer(index);
	if (!buffer)
	{
		// todo
	}
	return *(buffer->ConstDataPtr() + (index & 2047));
}

template <class V>
V& clsArrayPrim<V>::Get(int index)
{
	clsArrayPrimBuffer<V>* buffer = GetBuffer(index);

	if (!buffer)
	{
		// todo
	}
	buffer->MarkDirty();

	return *(buffer->DataPtr() + (index & 2047));
}

template <class V>
void clsArrayPrim<V>::Release() const
{
	const_cast<clsArrayPrim<V>*>(this)->Prune(-1);
}

template <class V>
void clsArrayPrim<V>::Prune(int index)
{
	if (m_Agent)
	{
		cowList<int> keys;
		clsPTrieIter<int, clsArrayPrimBuffer<V>, 1> iter(m_Map.ConstGet());
		iter.First();
		while (!iter.IsDone())
		{
			if (index < 0 || iter.CurrentKey() != index)
			{
				int val = 2048;
				if (index + 2048 > m_Size)
				{
					val = m_Size - iter.CurrentKey();
				}
				
				m_Agent->Store(iter.CurrentKey(), val, iter.CurrentValue().ConstDataPtr());
				keys.Append(iter.CurrentKey());
			}
			iter.Next();
		}

		cowListIter<int> iterInt(keys);
		iterInt.First();
		while (!iterInt.NotDone())
		{
			// todo
			iterInt.Next();
		}
	}
}

template <class V>
clsArrayPrimBuffer<V>* clsArrayPrim<V>::GetBuffer(int index)
{
	if (index < 0 || index > m_Size)
		return 0;

	Prune(index);

	clsPTrieIter<int, clsArrayPrimBuffer<V>, 1> iter(m_Map.ConstGet());
	iter.First();
	while (!iter.IsDone() )
	{
		if ( iter.CurrentKey() == index)
		{
			//return &iter.CurrentValue();
			return new clsArrayPrimBuffer<V>(iter.CurrentValue());
		}
		iter.Next();
	}
	return new clsArrayPrimBuffer<V>();
}

#endif
