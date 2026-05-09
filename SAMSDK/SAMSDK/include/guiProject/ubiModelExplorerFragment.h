/* -*- mode: c++ -*- */
#ifndef ubiModelExplorerFragment_h
#define ubiModelExplorerFragment_h


// Begin local includes

#include <gfwContainerFragment.h>
#include <omuPrimType.h>


// Explorer tree fragment for models.
class ubiModelExplorerFragment : public gfwContainerFragment
{
public:

    // Constructor.
    ubiModelExplorerFragment(
        const QString& text,
        QIcon* icon,
        const QString& attribute,
        uint options,
        const gfwListExplorerFunctionData& mgtFunctions,
        uint defaultAction,
        const gfwListExplorerFunctionData& instanceMgtFunctions,
        uint instanceDefaultAction,
        QObject* functionsTarget
    );

    // Destructor.
    ~ubiModelExplorerFragment();

    gfwListExplorerObjectInfo getItemInfo(
        qryGDictProxy* proxy,          ///< Proxy to the kernel container.
        const cowListInt& indices,     ///< List with item indices.
        const qryGContext& path        ///< Path to the container.
    );

private:

    void contextChanged();
    static void contextCB(void* self, bool ok);

    QString lastModel;
    omuObjectToDisplayTypeEnm lastType;
};

#endif   // #ifdef ubiModelExplorerFragment_h