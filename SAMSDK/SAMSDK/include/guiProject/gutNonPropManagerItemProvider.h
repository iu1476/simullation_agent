/* -*- mode: c++ -*- */
#ifndef gutNonPropManagerItemProvider_h
#define gutNonPropManagerItemProvider_h


// Begin local includes
#include <SAMTupleKeyword.h>
#include <cowListString.h>
#include <gfwManagementFunctions.h>
#include <gutNonPropRepository.h>
#include <gutNonPropManagerTable.h>
#include <gfwManagerItemProvider.h>

//class gutNonPropManagerItemProvider;


/**
   This class is an item provider for the items in a manager table.
   We derive from gfwManagerItemProvider to get access to some
   protected methods.
 */
class gutNonPropManagerItemProvider : public gfwManagerItemProvider
{
   Q_OBJECT

public:

    /// Constructor.

    ///< Source repository
    ///< Index of the column containing item names
    gutNonPropManagerItemProvider(gutNonPropRepository *repository, int column = 1);

    /// Destructor.
    ~gutNonPropManagerItemProvider();

    /*todo
    int onCmdHandleSuppress(FXObject*,FXSelector,void*);
    int onCmdHandleResume(FXObject*,FXSelector,void*);
    */
protected:
    gutNonPropRepository *m_repository;      ///< Source repository
    void updateRowBackground(QObject* sender, void* ptr);

private:
    QColor suppressedColor;
    QColor normalColor;
    QColor backgroundColor;
    gutNonPropRepository* nonPropRepository; // 56, 7
};


#endif  // #ifdef gutNonPropManagerItemProvider_h
