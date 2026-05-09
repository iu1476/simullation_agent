#ifndef odmBaseDataSet_h
#define odmBaseDataSet_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <colShared.h>
#include <odmKeyRef.h>
#include <QString>

//
// SECTION: Class definition
//

///////////////////////////////////////////////////////////////////////////////


enum odmDataSetTypeEnm
{
    odm_RES_DATA_SET_TYPE,
    odm_CUT_DATA_SET_TYPE,
    odm_BC_DATA_SET_TYPE,
    odm_ORIENT_DATA_SET_TYPE,
    odm_STATUS_DATA_SET_TYPE,
    odm_FREE_BODY_DATA_SET_TYPE,
    odm_VOID_DATA_SET_TYPE
};

/**
 *  Data set.
 */

class odmBaseDataSet : public colShared
{
    friend class odmFrame;

public:
    /// Destructor
    virtual ~odmBaseDataSet();

    odmDataSetTypeEnm getBaseDataSetType() const { return m_data_set_type; }
    virtual QString Describe(int level, int shift) const;

protected:
    /// Constructor
    odmBaseDataSet(odmDataSetTypeEnm set_type);

    /// Copy constructor
    odmBaseDataSet(const odmBaseDataSet& copy);
    /// Assignment operator
    odmBaseDataSet& operator=(const odmBaseDataSet& rhs);

protected:
    odmDataSetTypeEnm m_data_set_type; // 12, 3
};

//odmKeyRefTree declaration

typedef odmBaseDataSet* odmBaseDataSetPtr;
OMIBTREE_DECL(odmKeyRef, odmBaseDataSetPtr, odmKeyRefDSTree);


#endif // #ifndef odmBaseDataSet_h