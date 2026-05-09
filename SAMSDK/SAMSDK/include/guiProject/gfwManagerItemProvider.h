/* -*- mode: c++ -*- */
#ifndef gfwManagerItemProvider_h
#define gfwManagerItemProvider_h


// Begin local includes

#include <SQTGAPI.h>
#include <QString>
#include <SAMTupleKeyword.h>


class gfwRepository;


/**
   This class is an item provider for the items in a manager table
   (or list). In addition to providing the items, it also makes
   sure that the selection remains consistant when the repository
   contents change.
 */
class SQTGAPI gfwManagerItemProvider : public QObject
{
    Q_OBJECT

public slots:
    void onCmdGetStringValue(QString&);
    void onCmdGetVersion(int&);
    int onFwdToSelection(void*);

public:

    /// Constructor.
    gfwManagerItemProvider(
        gfwRepository* repository,     ///< Source repository
        int column = 0                ///< Index of the column containing item names
    );

    /// Destructor.
    ~gfwManagerItemProvider();


    // Returns the selected items.
    QString getSelectedItems() const
    {
        return m_selection->getValues();
    }

protected:

    gfwRepository* m_repository;     ///< 8, 1 Source repository
    SAMTupleKeyword* m_selection;   ///< 16, 2 Selected items
    int m_column;                   ///< 24, 6 Index of the column containing item names
};

#endif  // #ifdef gfwManagerItemProvider_h