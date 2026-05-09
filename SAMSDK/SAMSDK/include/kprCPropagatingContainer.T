#ifndef kprCPropagatingContainer_T
#define kprCPropagatingContainer_T

#include <kprCPropagatingContainer.h>

#include <omiGetTimeOfDay.h>

#include <cowArrayCOW.T>
#include <clsxcMap.T>

#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>
#include <omuPrimTuple.h>
#include <omuCmdHistory.h>
#include <omuChangeHistory.h>

template <class PropagatingEO>
kprCPropagatingContainer<PropagatingEO>::kprCPropagatingContainer()
	: mdlRepository(), m_ClsUid(clsUid::AllocateUid())
{
	UpdateTimeStamp("");
}

template <class PropagatingEO>
kprCPropagatingContainer<PropagatingEO>::~kprCPropagatingContainer()
{

}

template <class PropagatingEO>
bool kprCPropagatingContainer<PropagatingEO>::Remove(const QString& key)
{
	return map.Remove(key);
}

template <class PropagatingEO>
bool kprCPropagatingContainer<PropagatingEO>::Insert(const QString& key, const PropagatingEO& eo)
{
	bool existed = map.IsMember(key);

	if (existed)
		return false;

	PropagatingEOCOW cow(eo);
	cow.Get().Initialize(procedures);
	cow.ConstGet().AssertValid();

	bool result = map.Insert(key, cow);

	if (result)
	{
		if (existed)
		{
			omuPrimTuple item(2, '(');
			item.Put("Remove");
			item.Put(key);
			omuChangeHistory::Instance().addChange(item);
		}

		omuPrimTuple changeData(4, '(');
		changeData.Put("Insert");
		changeData.Put(key);
		changeData.Put(-99);
		omuChangeHistory::Instance().addChange(changeData);

	}
	return result;
}
template <class PropagatingEO>
bool kprCPropagatingContainer<PropagatingEO>::IsMember(const QString& key) const
{
	return map.IsMember(key);
}
template <class PropagatingEO>
bool kprCPropagatingContainer<PropagatingEO>::IsEmpty() const
{
	return map.IsEmpty();
}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::Clear()
{
	map.Clear();
}
template <class PropagatingEO>
cowListString kprCPropagatingContainer<PropagatingEO>::Keys() const
{
	cowListString result;
	cowConstMapIterator<QString, PropagatingEOCOW> iter(map);
	iter.First();
	while (!iter.IsDone())
	{
		result.Append(iter.CurrentKey());
		iter.Next();
	}
	return result;
}

template <class PropagatingEO>
int kprCPropagatingContainer<PropagatingEO>::Size() const
{
	return map.Size();
}
template <class PropagatingEO>
int kprCPropagatingContainer<PropagatingEO>::UnsuppressedSize() const
{
	int suppressedSize = 0;
	cowConstMapIterator<QString, PropagatingEOCOW> iter(map);
	iter.First();
	while (!iter.IsDone())
	{
		if (iter.CurrentValue().ConstGet().IsSuppressed())
			++suppressedSize;
		iter.Next();
	}
	return map.Size() - suppressedSize;
}

template <class PropagatingEO>
bool kprCPropagatingContainer<PropagatingEO>::ForcedInsert(const QString& key, const PropagatingEO& eo)
{
	PropagatingEOCOW cow(eo);
	cow.Get().InitializeStateValues(procedures);
	cow.ConstGet().AssertValid();

	return map.Insert(key, cow);
}

template <class PropagatingEO>
rgnCRegionList kprCPropagatingContainer<PropagatingEO>::DanglingRegions(const rgnCRegionList& regions) const
{
	// todo
	rgnCRegionList list;
	return list;
}
template <class PropagatingEO>
rgnCRegionList kprCPropagatingContainer<PropagatingEO>::DanglingRegions()
{
	// todo
	rgnCRegionList list;
	return list;
}

template <class PropagatingEO>
PropagatingEO& kprCPropagatingContainer<PropagatingEO>::Get(const QString& key)
{
	return map.Get(key).Get();
}
template <class PropagatingEO>
const PropagatingEO& kprCPropagatingContainer<PropagatingEO>::ConstGet(const QString& key) const
{
	return map.ConstGet(key).ConstGet();
}

template <class PropagatingEO>
mdlExtension* kprCPropagatingContainer<PropagatingEO>::Copy() const
{
	return new kprCPropagatingContainer<PropagatingEO>(*this);
}

template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::UpdateSteps(const kprCStepNameProcedurePairList& list,
	const QString& stepName,
	bool suppress)
{
	invalidKeys.Clear();

	int curLen = procedures.Length();
	int tgrLen = list.Length();
	if (curLen != tgrLen)
	{
		omuPrimTuple item(1, '(');
		item.Put("RedoSummary");
		omuChangeHistory::Instance().addChange(item);
	}

	if (curLen < tgrLen)
	{
		InsertStep(list);
	}
	else if (curLen == tgrLen)
	{
		for (int i = 0; i < curLen; ++i)
		{
			const kprCStepNameProcedurePair& tgrPair = list.ConstGet(i);
			const kprCStepNameProcedurePair& curPair = procedures.ConstGet(i);

			if (curPair.stepName.compare(tgrPair.stepName) != 0)
			{
				RenameStep(list);
				break;
			}

			if (curPair.procedure.HasValue() && tgrPair.procedure.HasValue())
			{
				if (curPair.procedure.ConstGet().DynTypeId() != tgrPair.procedure.ConstGet().DynTypeId())
				{
					ReplaceStep(list);
					break;
				}
			}

		}

		if (!stepName.isEmpty())
			SuppressResumeStep(list, stepName, suppress);
	}
	else
	{
		RemoveStep(list);
	}

	// todo
	// history;
}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::ClearStep(const QString& stepName)
{
	// todo
}

template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::ClearSteps()
{
	// todo
}

template <class PropagatingEO>
typTypeTag kprCPropagatingContainer<PropagatingEO>::DynTypeId() const
{
	return kprCPropagatingContainer<PropagatingEO>::TypeId();
}


template <class PropagatingEO>
kprCPropagatingContainer<PropagatingEO>::kprCPropagatingContainer(const clsReadVisitor& rv, bool wrapped)
	:	mdlRepository(CLS_READ_BASE(rv)),
		procedures(CLS_READ_OBJ(rv, procedures)),
		map(CLS_READ_OBJ(rv, map)),
		danglingRegions(CLS_READ_OBJ(rv, danglingRegions)),
		m_ClsUid(rv.GetUid())
{
	UpdateTimeStamp("");
}

template <class PropagatingEO>
void* kprCPropagatingContainer<PropagatingEO>::Ctor(clsReadVisitor& rv)
{
	return new kprCPropagatingContainer<PropagatingEO>(rv);
}

template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_BASE(wv, mdlRepository);
	CLS_WRITE_OBJ(wv, procedures, procedures);
	CLS_WRITE_OBJ(wv, map, map);
	CLS_WRITE_OBJ(wv, danglingRegions, danglingRegions);
}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::InitializeMetadata(clsClassRegistrar& reg)
{
	reg.CreateClassMD(
		typArchCompTable::GetName(kprCPropagatingContainer<PropagatingEO>::TypeId()),
		kprCPropagatingContainer<PropagatingEO>::TypeId(),
		510,
		kprCPropagatingContainer<PropagatingEO>::Ctor,
		mdlRepository::TypeId())
		.CLS_ATTR_xo1DArrayList(procedures)
		.CLS_ATTR_xcMap(map)
		.CLS_ATTR_xoList(danglingRegions);
}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::NewUid()
{
	mdlRepository::NewUid();
	m_ClsUid.NewUid();
}

template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::UpdateTimeStamp(const QString& aa)
{
	_timestamp = omiGetTimeCounter();
	if (!aa.isEmpty())
		deltaList.AppendUnlessMember(aa);
}

template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::InsertStep(const kprCStepNameProcedurePairList& list)
{
	int pos;
	for (pos = 0; pos < procedures.Length(); ++pos)
	{
		const kprCStepNameProcedurePair& curPair = procedures.ConstGet(pos);
		const kprCStepNameProcedurePair& tgrPair = list.ConstGet(pos);
		if (curPair.stepName.compare(tgrPair.stepName) != 0)
			break;
	}

	cowListString keys = Keys();
	cowListStringIT iter(keys);
	iter.First();
	while (iter.NotDone())
	{
		PropagatingEO& eo = map.Get(iter.CurrentItem()).Get();
		eo.InsertStep(pos, list.ConstGet(pos));

		cowListString histories = omuCmdHistory::Instance().GetHistory();
		if (histories.Length())
		{
			omuPrimTuple item(4, '(');
			item.Put("Modify");
			item.Put(iter.CurrentItem());
			QString cmd = histories.Last();
			cmd.append(".");
			cmd.append(iter.CurrentItem());
			omuChangeHistory::Instance().addChange(item);
		}
		iter.Next();
	}
	procedures = list;
}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::RemoveStep(const kprCStepNameProcedurePairList& list)
{
	int pos;
	for (pos = 0; pos < list.Length(); ++pos)
	{
		const kprCStepNameProcedurePair& curPair = procedures.ConstGet(pos);
		const kprCStepNameProcedurePair& tgrPair = list.ConstGet(pos);
		if (curPair.stepName.compare(tgrPair.stepName) != 0)
			break;
	}

	const kprCStepNameProcedurePair& pair = procedures.ConstGet(pos);

	cowListString keys = Keys();
	cowListStringIT iter(keys);
	iter.First();
	while (iter.NotDone())
	{
		PropagatingEO& eo = map.Get(iter.CurrentItem()).Get();
		if (eo.CreateStepName().compare(pair.stepName) == 0)
		{
			rgnCRegionList rgns = eo.Regions(rgnC_INTERNAL);
			map.Remove(iter.CurrentItem());
			danglingRegions.Concatenate(DanglingRegions(rgns));
			// todo, command history
		}
		else
		{
			eo.RemoveStep(pair.stepName);
			// todo, command history
		}
		iter.Next();
	}

	procedures = list;

}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::RenameStep(const kprCStepNameProcedurePairList&)
{
	// todo
}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::ReplaceStep(const kprCStepNameProcedurePairList&)
{
	// todo
}
template <class PropagatingEO>
void kprCPropagatingContainer<PropagatingEO>::SuppressResumeStep(const kprCStepNameProcedurePairList&,
	const QString& suppressResumeStepName,
	bool suppressStep)
{
	// todo
}

#endif