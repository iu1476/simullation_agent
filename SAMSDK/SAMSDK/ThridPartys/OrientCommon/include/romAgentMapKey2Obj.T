#ifndef romAgentMapKey2Obj_T
#define romAgentMapKey2Obj_T

#include <romAgentMapKey2Obj.h>
#include <romTransporter.h>
#include <romMementoWrite.h>

#include <rfmDatabase.h>
#include <rfmFieldHandle.h>

#include <clsExtQuant.h>


template <class K>
romAgentMapKey2Obj<K>::romAgentMapKey2Obj(romTransporter& transporter, int oid)
	:	clsAgentMapKey2Obj<K>(),
		m_RefCount(0),
		m_Transporter(transporter),
		m_Table(m_Transporter.Database().Table(romAgentMapKey2Obj<K>::TableName(), clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_MAP", 512), -1)),
		m_Oid(oid),
		m_Iter(m_StatMap)
{
	m_Table.Flush();
}

template <class K>
romAgentMapKey2Obj<K>::romAgentMapKey2Obj(romTransporter& transporter, int oid, const rfmHandle& handle)
	:	clsAgentMapKey2Obj<K>(),
		m_RefCount(0),
		m_Transporter(transporter),
		m_Table(m_Transporter.Database().Table(handle, clsExtQuant::Instance().ExtentQuantum("EXTENT_QUANTUM_COL_MAP", 512), -1)),
		m_Oid(oid),
		m_Iter(m_StatMap)
{
	romAgentMapKey2Obj<K>::LoadStatMap();
}

template <class K>
romAgentMapKey2Obj<K>::~romAgentMapKey2Obj()
{

}

template <class K>
bool romAgentMapKey2Obj<K>::Snap(void)
{
	bool result = m_Table.Snap();
	if (result)
	{
		m_Table.Seek(0);
		romAgentMapKey2Obj<K>::LoadStatMap();
		result = true;
	}
	return result;
}

template <class K>
void romAgentMapKey2Obj<K>::Flush(void)
{
	m_Table.Flush();
}

template <class K>
void romAgentMapKey2Obj<K>::First()
{
	m_Iter.First();
}

template <class K>
void romAgentMapKey2Obj<K>::Next()
{
	m_Iter.Next();
}

template <class K>
bool romAgentMapKey2Obj<K>::IsDone() const
{
	return m_Iter.IsDone();
}

template <class K>
const K& romAgentMapKey2Obj<K>::Key() const
{
	return const_cast< romAgentMapKey2Obj<K>* >(this)->m_Iter.CurrentKey();
}

template <class K>
const clsIntCOW* romAgentMapKey2Obj<K>::Get(const K& key, typTypeTag baseCid)
{
	const romAgentMapKey2ObjStat& stat = m_StatMap.ConstGet(key);
	rfmRow row = m_Table.ReadRow(stat.m_Ordinal);

	rfmFieldHandle oidField("OID", 0);
	rfmFieldHandle clsIdField("ClassID", 1);

	return m_Transporter.CheckReadObjCow(
		row.ReadFieldInt(oidField),
		row.ReadFieldInt(clsIdField),
		baseCid);
}

template <class K>
bool romAgentMapKey2Obj<K>::DoWrite(const K& key) const
{
	if (m_StatMap.IsMember(key))
	{
		const romAgentMapKey2ObjStat& stat = m_StatMap.ConstGet(key);
		if (!stat.m_Dirty && stat.m_Present)
			return false;
	}
	return true;
}

template <class K>
bool romAgentMapKey2Obj<K>::Present(const K& key) const
{
	if (m_StatMap.IsMember(key))
		return m_StatMap.ConstGet(key).m_Present;

	return 0;
}

template <class K>
void romAgentMapKey2Obj<K>::SetDirty(const K& key)
{
	if (m_StatMap.IsMember(key))
		m_StatMap.Get(key).m_Dirty = 1;
}

template <class K>
void romAgentMapKey2Obj<K>::Remove(const K& key)
{
	if (m_StatMap.IsMember(key))
	{
		rfmRow row = m_Table.UpdateRow(m_Oid);
		rfmFieldHandle oidField("OID", 0);
		rfmFieldHandle clsIdField("ClassID", 1);
		row.WriteFieldInt(oidField, -1);
		row.WriteFieldInt(clsIdField, 1);
	}
}

template <class K>
void romAgentMapKey2Obj<K>::RefCountInc(void)
{
	++m_RefCount;
}

template <class K>
void romAgentMapKey2Obj<K>::RefCountDec(void)
{
	--m_RefCount;
}

template <class K>
int romAgentMapKey2Obj<K>::GetRefCount(void) const
{
	return m_RefCount;
}

template <class K>
void romAgentMapKey2Obj<K>::Release(void) const
{
	const_cast<romTransporter&>(m_Transporter).CowBarn().Clear();
}

template <class K>
bool romAgentMapKey2Obj<K>::ReadOnly(void) const
{
	return m_Transporter.Database().ReadOnly();
}

template <class K>
void romAgentMapKey2Obj<K>::RegisterPC(clsPC* pc) const
{
	m_Transporter.RegisterPC(pc);
}

#endif
