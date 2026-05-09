#ifndef clsListObj_T
#define clsListObj_T

#include <cowList.T>

#include <clsListObj.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsTypeTable.h>
#include <clsMementoWrite.h>
#include <romMementoWrite.h>
#include <clsAgentRequestListObj.h>


#include <nexAssertException.h>
#include <nexTextException.h>
#include <nexExceptionHandling.h>

template <class V, class C>
clsListObj<V, C>::clsListObj()
	:	m_List(),
		m_Dirty(0),
		m_Agent(0)
{
	// do nothing
}

template <class V, class C>
clsListObj<V, C>::clsListObj(const clsListObj<V, C>& source)
	:	m_List(source.m_List),
		m_Dirty(source.m_Dirty),
		m_Agent(source.m_Agent),
		m_ClsUid(source.m_ClsUid)
{
	if (m_Agent)
	{
		m_Agent->RefCountInc();
		m_Agent->RegisterPC(this);
	}
}

template <class V, class C>
clsListObj<V, C>::clsListObj(const clsReadVisitor& rv) 
	:	m_Dirty(0), 
		m_Agent(rv.MakeAgent(m_Agent)),
		m_ClsUid(rv.GetUid())
{
	m_Agent->RefCountInc();

	for (int i = 0; i < m_Agent->Size(); ++i)
	{
		// todo
		//m_List.Resize(m_List.Length() + 1);
		const_cast<clsListObj<V, C>*>(this)->m_List.Append(0);
	}
	m_Agent->RegisterPC(this);
}

template <class V, class C>
clsListObj<V, C>::~clsListObj()
{

}

template <class V, class C>
void clsListObj<V, C>::Presize(int size)
{
	if (!m_Agent)
	{
		m_List.Resize(size);
	}
}

template <class V, class C>
clsListObj<V, C>& clsListObj<V, C>::operator=(const clsListObj<V, C>& source)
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

		m_List = source.m_List;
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

template <class V, class C>
void clsListObj<V, C>::DBWrite(const clsWriteVisitor& wv) const
{
	
	CLS_WRITE_CHECK(wv);
	wv.CheckCollectionType(cls_ColListObjT);
	if (!m_Agent)
	{
		//clsAgentListObj* agent = wv.MakeAgentListObj();
		clsAgentListObj* agent = wv.MakeAgent(m_Agent);
		const_cast<clsListObj<V, C>*>(this)->m_Agent = agent;
		agent->RefCountInc();
		agent->RegisterPC(const_cast<clsListObj<V, C>*>(this));
		if (m_List.Length() <= 0)
		{
			int agentSize = agent->Size();
			if (agentSize > 0)
			{
				do
				{
					// TODO
					const_cast<clsListObj<V, C>*>(this)->Append(0);
					--agentSize;
				} while (agentSize);

			}
		}
		else
		{
			SAM_THROW(nexAssertException("cls_ListObj::DBWrite: Index conflicts(s) in list."));
		}
		Flush();
	}
	
}

template <class V, class C>
typTypeTag clsListObj<V, C>::DynTypeId() const
{
	return TYP_TIX_clsList;
}

template <class V, class C>
typTypeTag clsListObj<V, C>::TypeId()
{
	return TYP_TIX_clsList;
}

template <class V, class C>
void* clsListObj<V, C>::Ctor(clsReadVisitor& rv)
{
	return new clsListObj<V, C>(rv);
}

template <class V, class C>
void clsListObj<V, C>::Flush() const
{
	if (m_Agent && m_Dirty && !m_Agent->ReadOnly())
	{
		int index = 0;
		const_cast<clsListObj<V, C>*>(this)->m_Dirty = 0;
		if (m_List.Length() > 0)
		{
			for (index = 0 ;index < m_List.Length();++index)
			{
				if (m_Agent->DoWrite(index))
				{
					
					clsAgentRequestListObj request(
						const_cast<clsListObj<V, C>*>(this)->m_Agent,
						index
					);
					clsWriteVisitor wv(request);//v7
					m_List.ConstGet(index).ConstGet().DBWrite(wv);
				}
			}
		}
		m_Agent->Flush();  
	}
}

template <class V, class C>
void clsListObj<V, C>::Detach()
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

template <class V, class C>
int clsListObj<V, C>::Snap(void) const
{
	int result = 0;
	if (!m_Agent || !m_Agent->Snap())
		return 0;
	if (m_Agent->Size() < m_List.Length())
	{
		int num = m_List.Length() - m_Agent->Size();
		if (num > 0)
		{
			do
			{
				// TODO
				//cow_CountedHld<udd_UserXYData>::cow_CountedHld<udd_UserXYData>(v7, 0i64);
				const_cast<clsListObj<V, C>*>(this)->Append(0);
				--num;
			} while (num);

		}
		const_cast<clsListObj<V, C>*>(this)->Release();

	}
	return 0;
}

template <class V, class C>
void clsListObj<V, C>::Release(int index) const
{
	if (m_Agent  && !m_Agent->DoWrite(index))  //DoWrite  40
	{
		const_cast<clsListObj<V, C>*>(this)->m_List.Get(index) = 0;
		m_Agent->Release();
		/*
		if (m_List.ConstGet(index).ConstGet() !=nullptr)   //(a1 + 24, a2) + 8
		{
			const_cast<clsListObj<V, C>*>(this)->m_List.Get(index) = 0;
			m_Agent->Release();
		}
		*/
	}
}

template <class V, class C>
void clsListObj<V, C>::Release(void) const
{
	if (m_Agent)
	{
		for (int i = 0; i < m_List.Length(); ++i)
		{
			if (m_Agent->DoWrite(i)>0)
			{
				if (i < 0 || i >= m_List.Length())
					abort();
				else
				{
					const_cast<clsListObj<V, C>*>(this)->m_List.Get(i) = 0;
					m_Agent->Release();
				}
			}
		}
		//m_Agent.Release();
	}
}

template <class V, class C>
int clsListObj<V, C>::Size() const
{
	// todo
	return m_List.Length();
}

template <class V, class C>
void clsListObj<V, C>::Append(const V& item)
{
	m_List.Append(item);
}

template <class V, class C>
void clsListObj<V, C>::Append(V* item)
{
	m_List.Append(*item);
}

template <class V, class C>
const V& clsListObj<V, C>::ConstGet(int index) const
{
	return ConstGetCOW(index).ConstGet();
}

template <class V, class C>
const C& clsListObj<V, C>::ConstGetCOW(int index) const
{
	if (index < 0 || index >= m_List.Length())
		abort();
	else
	{
		// todo
		/*
		if (!m_Agent)
		{
			SAM_THROW(nexAssertException("cls_ListObj::ConstGetCOW - no agent, can't load object."));
		}
		// todo
		*/
	}
	return m_List.ConstGet(index);
}


template <class V, class C>
V& clsListObj<V, C>::Get(int index)
{
	if (index < 0 || index >= m_List.Length())
		abort();
	else
	{
		// todo
		/*
		if (!m_Agent)
		{
			SAM_THROW(nexAssertException("cls_ListObj::Get - no agent, can't load object."));
		}
		*/
	}
	return m_List.Get(index).Get();
}

#endif