#ifndef clsMap2Obj_T
#define clsMap2Obj_T

#include <clsMap2Obj.h>
#include <clsAgentRequestMapKey2Obj.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsTypeTable.h>

template <class K, class V, class C>
clsMap2Obj<K, V, C>::clsMap2Obj()
	:	m_Agent(0),
		m_Dirty(0)
{

}

template <class K, class V, class C>
clsMap2Obj<K, V, C>::clsMap2Obj(const clsMap2Obj<K, V, C>& source)
	:	m_Map(source.m_Map),
		m_Agent(source.m_Agent),
		m_Dirty(source.m_Dirty),
		m_ClsUid(source.m_ClsUid)
{
	if (m_Agent)
	{
		m_Agent->RefCountInc();
		m_Agent->RegisterPC(this);
	}
}

template <class K, class V, class C>
clsMap2Obj<K, V, C>::clsMap2Obj(const clsReadVisitor& rv)
	:	m_Agent(rv.MakeAgent(m_Agent)),
		m_Dirty(0),
		m_ClsUid(rv.GetUid())
{
	m_Agent->RefCountInc();
	m_Agent->First();
	while (!m_Agent->IsDone())
	{
		DoInsert(m_Agent->Key(), 0);
		m_Agent->Next();
	}

	m_Agent->RegisterPC(this);
}

template <class K, class V, class C>
clsMap2Obj<K, V, C>::~clsMap2Obj()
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


template <class K, class V, class C>
clsMap2Obj<K, V, C>& clsMap2Obj<K, V, C>::operator=(const clsMap2Obj<K, V, C>& source)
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
		m_Dirty = source.m_Dirty;
		m_ClsUid = source.m_ClsUid;

		if (m_Agent)
		{
			m_Agent->RefCountInc();
			m_Agent->RegisterPC(this);
		}
	}

	return *this;
}

template <class K, class V, class C>
void clsMap2Obj<K, V, C>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);

	K* flag = 0;
	wv.CheckCollectionType(clsCollectionTypeFix(cls_ColMapKey2ObjT, flag));
	if (!m_Agent)
	{
		clsAgentMapKey2Obj<K>* agent = wv.MakeAgent(m_Agent);
		const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent = agent;
		agent->RefCountInc();
		agent->RegisterPC(const_cast<clsMap2Obj<K, V, C>*>(this));
		agent->First();
		while (!agent->IsDone())
		{
			const K& key = agent->Key();

			if (!m_Map.IsMember(key))
			{
				// todo, print error
			}

			const_cast<clsMap2Obj<K, V, C>*>(this)->DoInsert(key, 0);
			agent->Next();
		}
		Flush();
	}
}

template <class K, class V, class C>
typTypeTag clsMap2Obj<K, V, C>::DynTypeId() const
{
	return TYP_TIX_clsMap;
}

template <class K, class V, class C>
typTypeTag clsMap2Obj<K, V, C>::TypeId()
{
	return TYP_TIX_clsMap;
}

template <class K, class V, class C>
void* clsMap2Obj<K, V, C>::Ctor(clsReadVisitor& rv)
{
	return new clsMap2Obj<K, V, C>(rv);
}

template <class K, class V, class C>
void clsMap2Obj<K, V, C>::Flush() const
{
	if (m_Agent && m_Dirty && !m_Agent->ReadOnly())
	{
		const_cast<clsMap2Obj<K, V, C>*>(this)->m_Dirty = 0;
		cowBtreeIterator<K, C> iter(m_Map);
		iter.First();
		while (!iter.IsDone())
		{
			if (m_Agent->DoWrite(iter.CurrentKey()))
			{
				clsAgentRequestMapKey2Obj<K> request(
					const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent,
					iter.CurrentKey()
				);
				clsWriteVisitor wv(request);
				iter.CurrentValue().ConstGet().DBWrite(wv);
			}
			iter.Next();
		}

		const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent->First();
		while (!m_Agent->IsDone())
		{
			const K& key = m_Agent->Key();
			if (!m_Map.IsMember(key))
				const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent->Remove(key);
			const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent->Next();
		}

		const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent->Flush();
	}
}

template <class K, class V, class C>
void clsMap2Obj<K, V, C>::Detach() 
{
	if (m_Agent)
	{
		m_Agent->RefCountDec();
		if (!m_Agent->GetRefCount())
		{
			Flush();
			delete m_Agent;
		}
		m_Agent = 0;
	}
	Unlink();
}

template <class K, class V, class C>
int clsMap2Obj<K, V, C>::Snap(void) const
{
	if (!m_Agent || !m_Agent->Snap())
		return 0;

	const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent->First();
	while (!m_Agent->IsDone())
	{
		const K& key = m_Agent->Key();
		if (m_Map.IsMember(key))
		{
			if (!m_Agent->Present(key))
				const_cast<clsMap2Obj<K, V, C>*>(this)->m_Map.Remove(key);
		}
		else if (m_Agent->Present(key))
		{
			const_cast<clsMap2Obj<K, V, C>*>(this)->DoInsert(key, 0);
		}
		const_cast<clsMap2Obj<K, V, C>*>(this)->m_Agent->Next();
	}
	return 1;
}

template <class K, class V, class C>
void clsMap2Obj<K, V, C>::Release(const K& key) const
{
	if (m_Agent && !m_Agent->DoWrite(key))
	{
		const_cast<clsMap2Obj<K, V, C>*>(this)->m_Map.Get(key) = 0;
		m_Agent->Release();
	}
}

template <class K, class V, class C>
void clsMap2Obj<K, V, C>::Release(void) const
{
	if (m_Agent)
	{
		cowBtreeIterator<K, C> iter(m_Map);
		iter.First();
		while (!iter.IsDone())
		{
			Release(iter.CurrentKey());
			iter.Next();
		}
		m_Agent->Release();
	}
}

template <class K, class V, class C>
bool clsMap2Obj<K, V, C>::Insert(const K& key, const V& val)
{
	if (m_Agent)
		m_Agent->SetDirty(key);

	m_Dirty = 1;

	return DoInsert(key, val);
}

template <class K, class V, class C>
bool clsMap2Obj<K, V, C>::Insert(const K& key, V* val)
{
	if (m_Agent)
		m_Agent->SetDirty(key);

	m_Dirty = 1;

	return DoInsert(key, val);
}

template <class K, class V, class C>
const V& clsMap2Obj<K, V, C>::ConstGet(const K& key) const
{
	if (m_Map.IsMember(key))
	{
		const C& cowObj = m_Map.ConstGet(key);
		if (cowObj.HasValue())
			return m_Map.ConstGet(key).ConstGet();
	}
	
	return LoadCOW(key).ConstGet();
}

template <class K, class V, class C>
V& clsMap2Obj<K, V, C>::Get(const K& key)
{
	if (!m_Map.IsMember(key))
		m_Map.InsertUnlessMember(key, *reinterpret_cast<const C*>(m_Agent->Get(key, V::TypeId())));

	if (m_Agent)
		m_Agent->SetDirty(key);

	m_Dirty = 1;

	return m_Map.Get(key).Get();
}

template <class K, class V, class C>
bool clsMap2Obj<K, V, C>::Remove(const K& key)
{
	return m_Map.Remove(key);
}

template <class K, class V, class C>
bool clsMap2Obj<K, V, C>::DoInsert(const K& key, const V& val)
{
	if (m_Map.InsertUnlessMember(key, val))
		return true;

	m_Map.Remove(key);
	return m_Map.InsertUnlessMember(key, val);
}

template <class K, class V, class C>
bool clsMap2Obj<K, V, C>::DoInsert(const K& key, V* val)
{
	if (m_Map.InsertUnlessMember(key, val))
		return true;

	m_Map.Remove(key);
	return m_Map.InsertUnlessMember(key, val);
}

template <class K, class V, class C>
const C& clsMap2Obj<K, V, C>::LoadCOW(const K& key) const
{
	const_cast<clsMap2Obj<K, V, C>*>(this)->m_Map.Get(key) = *reinterpret_cast<const C*>(m_Agent->Get(key, V::TypeId()));
	return m_Map.ConstGet(key);
}

template <class K, class V, class C>
clsMap2ObjIter<K, V, C>::clsMap2ObjIter(const clsMap2Obj<K, V, C>& map)
	:	m_Map(map),
		m_Iter(m_Map.m_Map)
{

}

template <class K, class V, class C>
const V& clsMap2ObjIter<K, V, C>::CurrentValue() const
{
	return m_Iter.CurrentValue().ConstGet();
}

template <class K, class V, class C>
clsMap2ObjIter<K, V, C>::clsMap2ObjIter(const clsMap2ObjIter<K, V, C>& source)
	:	m_Map(source.m_Map),
		m_Iter(m_Map.m_Map)

{

}

#include <cowBtree.T>

#endif