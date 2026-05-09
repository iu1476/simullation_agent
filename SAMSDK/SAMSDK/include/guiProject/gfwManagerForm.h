/* -*- mode: c++ -*- */
#ifndef gfwManagerForm_h
#define gfwManagerForm_h

// Includes

// Begin Local Includes
#include <SQTGAPI.h>
#include <SAMForm.h>

class gfwRepository;
class gfwManagerDB;
class gfwFunctionData;


/// This class contains initialization data for tables of manager dialogs.
/// See gfwallocateFormData.h for convenience functions to create arrays
/// of these objects statically.
class gfwColumnData
{
public:
    QString title;             ///< Column title
    uint width;               ///< Column width
    gfwColumnData(const QString& t, uint w) :title(t), width(w) {}
    gfwColumnData() :width(0) {}
    static const gfwColumnData* allocate(const gfwColumnData*, int);
};

/// This class contains initialization data for GUI items invoking
/// management functions. See gfwallocateFormData.h for convenience
/// functions to create arrays of these objects statically.
class gfwFunctionData
{
public:
    uint function;                 ///< Function ID.
    QString name;	     ///< User-readable function name.
    QString aliasName;         ///< Widget alias name.
    gfwFunctionData(uint func, const QString& nm, const char* anm)
        :function(func), name(nm), aliasName(anm) {}
    gfwFunctionData()
        :function(0) {}
    static const gfwFunctionData* allocate(const gfwFunctionData*, int);
};

/**
   This class is a form for manager dialogs.
 */
class SQTGAPI gfwManagerForm : public SAMForm
{
    Q_OBJECT
public:

    /// Constructor.
    gfwManagerForm(
        SAMGuiObjectManager* owner,
        gfwRepository* repo,           ///< Object repository.
        const QString& title,          ///< Manager dialog title.
        const QString& prefix,         ///< Widget alias prefix for dialog.
        uint btnFlags = 0,            ///< Button placement flag.
        const gfwFunctionData* funcs = NULL,   ///< Array with functions to show.
        const gfwColumnData* cols = NULL       ///< Array with table column data.
    );

    /// Destructor.
    ~gfwManagerForm();

	QString oncurrentSelected();
	int getTableRowCountFromDB() const;
    /// Delete arrays of gfwColumnData and gfwFunctionData objects
    /// allocated via their allocate methods.
    static void Finalize();

    /// Implement to return false so managers stay posted during context changes
    virtual bool okToCancel();

protected:
    /// Returns the manager dialog.
    SAMDialog* getFirstDialog();

    gfwRepository* repository; // 192, 24
    QString dialogTitle; // 200, 25; 208, 26
    QString aliasPrefix; // 216, 27; 224, 28

    uint options; // 232, 58
    const gfwFunctionData* functionData; // 240, 30 
    const gfwColumnData* columnData; // 248, 31

    gfwManagerDB* dialog; // 256, 32
};


#endif  // #ifdef gfwManagerForm_h