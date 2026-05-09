#ifndef odmModelCat_h
#define odmModelCat_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <omiBtree.h>
#include <omuVarrayPtr.h>
#include <odmModel.h>

OMIBTREE_DECL(QString, int, odmModelMap);

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

/**
 *  A singleton containing for all models opened in the session.
 */

class odmModelCat : public omiSingleton<odmModelCat>
{
    friend class omiSingleton<odmModelCat>;

public:
    ~odmModelCat();

    /// Creates a model and inserts it into catalog
    /// Bump reference count if object already exists
    odmModel* createModel(
        const QString& model,
        const QString& fileName,
        int type, // odmDatabaseTypeEnm
        odmModelAccess* modelAccess
    );

    odmModel* referenceModel(odmModel* exitingModel);

    /// Update odm model from odb
    void updateModel(const QString& modelName, int type);

    /// Removes a model from the catalog
    /// Decrements the reference count; deletes the model if the count goes to zero
    void removeModel(const QString& modelName, int type);
    void removeModel(odmModel* model);
    void releaseCache(odmCacheTypeEnm cache_type = odm_ALL_CACHE);

    /// Return a model by index
    odmModel* getModel(int id);
    const odmModel* constGetModel(int id) const;

    /// Return a model found by shortcut path
    odmModel* getModel(const QString& modelPath, int type);
    const odmModel* constGetModel(const QString& modelPath, int type) const;

    /// Return the number of models in the catalog
    unsigned int size() { return m_models.Length(); }

    ///Print cache information
    cowListString printCache(int level, odmCacheTypeEnm cache_type) const;

    odmModelMap& modelMap(int type);

private:
    /// Private constructor
    odmModelCat();

    // Reset map 
    void resetModelMap(int index);

private:
    // Undefined copy constructor
    odmModelCat(const odmModelCat& copy);

    // Undefined assignment operator 
    odmModelCat& operator=(const odmModelCat& rhs);

private:
    omuVarrayPtr m_models;   ///< 0, 0 Virtual array of models
    odmModelMap m_modelMap;  ///< 32 Map from model shortcut path to array index
    odmModelMap m_statModelMap;  ///< 32 Map from model shortcut path to array index
};

#endif  // #ifdef odmModelCat_h