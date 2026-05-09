/* -*- mode: c++ -*- */
#ifndef kurPropagatingContainerIntObj_T
#define kurPropagatingContainerIntObj_T

#include <kurPropagatingContainerIntObj.h>
#include <basBasis.h>
#include <asoKSceneManager.h>

template <class PropagatingContainer>
kurPropagatingContainerIntObj<PropagatingContainer>::kurPropagatingContainerIntObj(const basShortcut<PropagatingContainer>& sc)
    : omuDictIntObjStrABC(), shortcut(sc), stepName(), bsc(sc)
{

}
template <class PropagatingContainer>
kurPropagatingContainerIntObj<PropagatingContainer>::kurPropagatingContainerIntObj(
    const basShortcut<PropagatingContainer>& sc, const QString& name)
    : omuDictIntObjStrABC(), shortcut(sc), stepName(name), bsc(sc)
{

}

template <class PropagatingContainer>
kurPropagatingContainerIntObj<PropagatingContainer>::~kurPropagatingContainerIntObj()
{

}

template <class PropagatingContainer>
omuPrimitive* kurPropagatingContainerIntObj<PropagatingContainer>::Copy() const
{
    return new kurPropagatingContainerIntObj<PropagatingContainer>(*this);
}

template <class PropagatingContainer>
int kurPropagatingContainerIntObj<PropagatingContainer>::Length() const
{
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const PropagatingContainer& container = shortcut.ConstGet(mdb);
    return container.Size();
}
template <class PropagatingContainer>
omuPrimitive* kurPropagatingContainerIntObj<PropagatingContainer>::Subscript(const QString& key) const
{
    return kurPropagatingContainerIntObj<PropagatingContainer>::GetIntObj(key);
}
template <class PropagatingContainer>
int kurPropagatingContainerIntObj<PropagatingContainer>::Assign(const QString& key, omuPrimitive* value)
{
    return 0;
}
template <class PropagatingContainer>
int kurPropagatingContainerIntObj<PropagatingContainer>::Remove(const QString& key)
{
    // todo
    basMdb mdb(basBasis::Instance()->Fetch());
    PropagatingContainer& container = shortcut.Get(mdb);
    if (container.IsMember(key))
    {
        if (container.Remove(key))
        {
			asoKSceneManager::Instance().Update(smg_Assembly, false, false);

            container.UpdateTimeStamp(key);
            basBasis::Instance()->Replace(mdb);
            return 1;
        }
    }
    return 0;
}
template <class PropagatingContainer>
omuPrimitive* kurPropagatingContainerIntObj<PropagatingContainer>::MultiRemove(omuArguments& args)
{
    // todo
    return 0;
}

template <class PropagatingContainer>
omuPrimList* kurPropagatingContainerIntObj<PropagatingContainer>::Values() const
{
    // todo
    return 0;
}
template <class PropagatingContainer>
cowListString kurPropagatingContainerIntObj<PropagatingContainer>::Keys() const
{
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const PropagatingContainer& container = shortcut.ConstGet(mdb);
    return container.Keys();
}
template <class PropagatingContainer>
omuPrimList* kurPropagatingContainerIntObj<PropagatingContainer>::Items() const 
{
    // todo
    return 0;
}
template <class PropagatingContainer>
omuPrimitive* kurPropagatingContainerIntObj<PropagatingContainer>::ChangeKey(
    const QString& oldKey, const QString& newKey)
{
    // todo
    return 0;
}
template <class PropagatingContainer>
bool kurPropagatingContainerIntObj<PropagatingContainer>::HasKey(const QString& key) const
{
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const PropagatingContainer& container = shortcut.ConstGet(mdb);
    return container.IsMember(key);
}

template <class PropagatingContainer>
bool kurPropagatingContainerIntObj<PropagatingContainer>::ProcessDeltaQuery() const
{
    // todo
    return false;
}
template <class PropagatingContainer>
omuPrimitive* kurPropagatingContainerIntObj<PropagatingContainer>::SummaryRow(const QString& key, int&) const
{
    // todo
    return 0;
}
template <class PropagatingContainer>
omuPrimitive* kurPropagatingContainerIntObj<PropagatingContainer>::Summary() const
{
    // todo
    return 0;
}

template <class PropagatingContainer>
void kurPropagatingContainerIntObj<PropagatingContainer>::RemoveHook(basMdb& mdb, const QString& key)
{
    // todo
}
#endif
