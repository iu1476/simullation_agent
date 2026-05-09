/* -*- mode: c++ -*- */
#ifndef kurRegionContainerIntObj_T
#define kurRegionContainerIntObj_T

#include <kurRegionContainerIntObj.h>
#include <basBasis.h>
#include <kcoCTypeTable.h>
#include <kcoKCouplingIntObj.h>
#include <kcoKTieIntObj.h>
#include <kcoKMPCIntObj.h>
#include <kcoKDAATieIntObj.h>

#include <asoKSceneManager.h>

#include <basMdb.h>
#include <basNewModel.h>
#include <omuPrimUtils.h>

#include <basShortcut.T>

template <class RegionContainer>
kurRegionContainerIntObj<RegionContainer>::kurRegionContainerIntObj(const basShortcut<RegionContainer>& sc)
    : omuDictIntObjStrABC(), shortcut(sc)
{
	omuInterfaceObj::DescribeType("kurRegionContainerIntObj", 0, 0);
}

template <class RegionContainer>
kurRegionContainerIntObj<RegionContainer>::~kurRegionContainerIntObj()
{

}

template <class RegionContainer>
omuPrimitive* kurRegionContainerIntObj<RegionContainer>::Copy() const
{
    return new kurRegionContainerIntObj<RegionContainer>(*this);
}

template <class RegionContainer>
int kurRegionContainerIntObj<RegionContainer>::Length() const
{
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const RegionContainer& container = shortcut.ConstGet(mdb);
    return container.Size();
}
template <class RegionContainer>
omuPrimitive* kurRegionContainerIntObj<RegionContainer>::Subscript(const QString& key) const
{
    return kurRegionContainerIntObj<RegionContainer>::GetIntObj(key);
}
template <class RegionContainer>
int kurRegionContainerIntObj<RegionContainer>::Assign(const QString& key, omuPrimitive* value)
{
    return 0;
}
template <class RegionContainer>
int kurRegionContainerIntObj<RegionContainer>::Remove(const QString& key)
 {
    // todo
    basMdb mdb(basBasis::Instance()->Fetch());
    RegionContainer& container = shortcut.Get(mdb);
    if (container.IsMember(key))
    {
        if (container.Remove(key))
        {
            container.UpdateTimeStamp(key);
            basBasis::Instance()->Replace(mdb);
			asoKSceneManager::Instance().Update(smg_Assembly, false, false);

            return 1;
        }
    }
    return 0;
}
template <class RegionContainer>
omuPrimitive* kurRegionContainerIntObj<RegionContainer>::MultiRemove(omuArguments& args)
{
    // todo
    return 0;
}

template <class RegionContainer>
omuPrimList* kurRegionContainerIntObj<RegionContainer>::Values() const
{
    // todo
    return 0;
}
template <class RegionContainer>
cowListString kurRegionContainerIntObj<RegionContainer>::Keys() const
{
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const RegionContainer& container = shortcut.ConstGet(mdb);
    return container.Keys();
}
template <class RegionContainer>
omuPrimList* kurRegionContainerIntObj<RegionContainer>::Items() const 
{
    // todo
    return 0;
}
template <class RegionContainer>
omuPrimitive* kurRegionContainerIntObj<RegionContainer>::ChangeKey(
    const QString& oldKey, const QString& newKey)
{
    // todo
    return 0;
}
template <class RegionContainer>
bool kurRegionContainerIntObj<RegionContainer>::HasKey(const QString& key) const
{
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const RegionContainer& container = shortcut.ConstGet(mdb);
    return container.IsMember(key);
}

template <class RegionContainer>
bool kurRegionContainerIntObj<RegionContainer>::ProcessDeltaQuery() const
{
    // todo
    return false;
}
template <class RegionContainer>
omuPrimitive* kurRegionContainerIntObj<RegionContainer>::SummaryRow(const QString& key, int&) const
{

    cowListString rowList;

    if (HasKey(key))
    {
        const kcoCConstraintContainer& constraints = shortcut.ConstGet(basBasis::Instance()->Fetch());
        cowListString names = constraints.Keys();
        const kcoCConstraint& constraint = constraints.ConstGet(key);
        QString typeValue;

        switch (constraint.DynTypeId())
        {
        case TYP_TIX_kcoCCoupling:
            typeValue = "Coupling";
            break;
        case TYP_TIX_kcoCTie:
            typeValue = "Tie";
            break;
        case TYP_TIX_kcoCMPC:
            typeValue = "MPC";
            break;
        case TYP_TIX_kcoCDAATie:
            typeValue = "DAA_STR_FSI";
            break;
        default:
            break;
        }
        rowList.Append("");
        rowList.Append(key);
        rowList.Append(typeValue);
    }

    return omuReturnPrim<QString>(rowList);
}
template <class RegionContainer>
omuPrimitive* kurRegionContainerIntObj<RegionContainer>::Summary() const
{
    const kcoCConstraintContainer& constraints = shortcut.ConstGet(basBasis::Instance()->Fetch());

    cowListString names = constraints.Keys();
    names.Sort();
    cow2DArrayString arr(names.Length(), 3);

    int rowIndex = 0;

    cowListStringIT iter(names);
    iter.First();
    while (iter.NotDone())
    {
        QString key = iter.CurrentItem();

        const kcoCConstraint& constraint = constraints.ConstGet(key);
        QString typeValue;

        // todo map
        switch (constraint.DynTypeId())
        {
        case TYP_TIX_kcoCCoupling:
            typeValue = "Coupling";
            break;
        case TYP_TIX_kcoCTie:
            typeValue = "Tie";
            break;
        case TYP_TIX_kcoCMPC:
            typeValue = "MPC";
            break;
        case TYP_TIX_kcoCDAATie:
            typeValue = "DAA_STR_FSI";
            break;
        default:
            break;
        }

        arr.Get(rowIndex, 0) = "";
        arr.Get(rowIndex, 1) = key;
        arr.Get(rowIndex, 2) = typeValue;
        rowIndex = rowIndex + 1;

        iter.Next();
    }
    return omuReturnPrim<QString>(arr);
}

template <class RegionContainer>
omuPrimitive* kurRegionContainerIntObj<RegionContainer>::GetIntObj(const QString& name) const
{
	omuPrimitive* result = 0;

	const kcoCConstraintContainer& constraints = shortcut.ConstGet(basBasis::Instance()->Fetch());
	if (!constraints.IsMember(name))
		return 0;
	const kcoCConstraint& constraint = constraints.ConstGet(name);
	kcoKConstraintInConstraintContainerShortcut constraintContainerSC(shortcut, name);
	kcoKConstraintShortcut constraintSC(constraintContainerSC);


	switch (constraint.DynTypeId())
	{
	case TYP_TIX_kcoCCoupling:
		result = new kcoKCouplingIntObj(constraintSC);
		break;
    case TYP_TIX_kcoCTie:
		result = new kcoKTieIntObj(constraintSC);
		break;
	case TYP_TIX_kcoCMPC:
		result = new kcoKMPCIntObj(constraintSC);
		break;

    case TYP_TIX_kcoCDAATie:
        result = new kcoKDAATieIntObj(constraintSC);
        break;
	default:
		break;
	}

	return result;
}

template <class RegionContainer>
void kurRegionContainerIntObj<RegionContainer>::ChangeKeyHook(basMdb& mdb, const QString& from, const QString& to)
{
	// todo
}

template <class RegionContainer>
void kurRegionContainerIntObj<RegionContainer>::RemoveHook(basMdb& mdb, const QString& key)
{
    // todo
}
#endif
