/* -*- mode: c++ -*- */
#ifndef gmlBody_h
#define gmlBody_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <caxStruct.h>
#include <gslMatrix.h>
#include <cowCountedHld.h>
#include <cowList.h>
#include <QString>
#include <omuTypes.h>
#include <omuVarray.h>

//
// Forward declarations
//
class gmlEntityList;
class gmlGeometricModel;


typedef omuVarray<caxBODY> caxBODYArray;

///
// Wrapper class around caxBody
//
class gmlCaxBody
{
public:

    gmlCaxBody();
    ///
    // Constructs gmlCaxBody object.
    //
    // geomModel - in - Reference to the geometric model.
    // iId       - in - Id of the model.
    //
    gmlCaxBody(const gmlGeometricModel& geomModel,
        int                        iId);

    ///
    // Constructs gmlCaxBody object.
    //
    // caxBody - in - Reference to ACIS body.
    // iId     - in - Id of the model.
    //
    gmlCaxBody(const caxBODY& caxBody,
        int              iId);

    ///
    // Destructs gmlCaxBody object.
    //
    // NOTE: Destructor does not delete the associated caxBODY.
    //
    virtual ~gmlCaxBody();

    ///
    // Gets the cax body.
    //
    caxBODY& GetCaxBody()
    {
        return m_caxBody;

    } // GetCaxBody

    ///
    // Gets the cax body.
    //
    const caxBODY& GetCaxBody() const
    {
        return m_caxBody;

    } // GetCaxBody
    ///
    // Gets the body entity pointer.
    //
    void* GetBodyPtr()
    {
        return m_caxBody.implPtr();

    } // GetBodyPtr

    ///
    // Gets the body entity pointer.
    //
    const void* GetBodyPtr() const
    {
        return m_caxBody.implPtr();

    } // GetBodyPtr

    ///
    // Checks this has a valid body.
    //
    bool HasValidBody() const
    {
        return !m_caxBody.empty();

    } // HasValidBody

    ///
    // Gets the id of the body.
    //
    int GetBodyId() const
    {
        return m_iBodyId;

    } // GetBodyId

    ///
    // Gets the id used for marking the geometrice entities.
    //
    int GetMarkId() const
    {
        return 1001 + m_iBodyId;

    } // GetMarkId

    ///
    // Deletes the associated ACIS body.
    //
    void DeleteBody();

    ///
    // Marks the body with body identifier.
    //
    void MarkBody();

    ///
    // Sets persistent id generic attribute to the body. Deletes any previously
    // attached generic attribute from the entity.
    //
    void SetPersIdGenAttribute();

    ///
    // Unmarks the body. Removes all the bool marks created by MarkBody call.
    //
    void UnmarkBody();



    ///
    // Returns the name of the boolean attribute.
    //
    static QString GetBoolAttrName()
    {
        return "SAM_BOOL_ATTR";

    } // GetBoolAttrName

    ///
    // Returns the name of the boolean parent attribute.
    //
    static QString GetBoolParentAttrName()
    {
        return "SAM_BOOL_PATTR";

    } // GetBoolParentAttrName

public:
    //---------------------------------------------------------------------
    // Operator methods.
    //---------------------------------------------------------------------

    ///
    // Assignment operator.
    //
    // body - in - gmlBody to be copied.
    //
    gmlCaxBody& operator=(const gmlCaxBody& gmlCaxBody);

private:
    ///
    // Sets persistent id generic attribute to the given entities. Deletes
    // any previously attached generic attribute from the entity.
    //
    // vEntity - in - Reference to list containing entities.
    //
    void SetPersIdGenAttribute(gmlEntityList& vEntity);

private:
    ///
    // Cax body.
    //
    caxBODY m_caxBody;

    ///
    // Flag to indicate that cells have been marked with body identifier.
    //
    bool m_qCellsMarked;

    ///
    // Flag to indicate that faces have been marked with body identifier.
    //
    bool m_qFacesMarked;

    ///
    // Flag to indicate that edges have been marked with body identifier.
    //
    bool m_qEdgesMarked;

    ///
    // Flag to indicate that vertices have been marked with body identifier.
    //
    bool m_qVerticesMarked;

    ///
    // Id of the body.
    //
    int m_iBodyId;

}; // Class gmlCaxBody

//
// Create counted holder for gmlCaxBody.
//
COWCOUNTEDHLD_DECL(gmlCaxBody, gmlCaxBodyHld);
COWLIST_DECL(gmlCaxBody, gmlCaxBodyList);

//
// Class to hold body and associated data for performing boolean.
//
class gmlBodyInstance
{
public:
    ///
    // Constructs default gmlBody object.
    //
    gmlBodyInstance();

    ///
    // Copy constructs gmlBody object using the given object.
    //
    gmlBodyInstance(const gmlBodyInstance& bodyInst);

    ///
    // Constructs gmlBody object.
    //
    // caxBodyHld - in - Reference to the gml cax body.
    // zXForm     - in - Reference to the transform associated with the model.
    //
    gmlBodyInstance(const gmlCaxBodyHld& caxBodyHld,
        const gslMatrix& zXForm);

    ///
    // Destructs gmlBodyInstance object.
    //
    // NOTE: Destructor does not delete the associated caxBODY.
    //
    virtual ~gmlBodyInstance();

    ///
    // Deletes the associated ACIS body.
    //
    void DeleteBody();

    ///
    // Gets the gml cax body.
    //
    gmlCaxBodyHld& GetGmlCaxBody()
    {
        return m_zBodyHld;

    } // GetGmlCaxBody

    ///
    // Gets the gml cax body.
    //
    const gmlCaxBodyHld& GetGmlCaxBody() const
    {
        return m_zBodyHld;

    } // GetGmlCaxBody

    ///
    // Makes a copy of the body.
    //
    // It is callers responsibilty to manage/delete the ACIS body created by
    // this call.
    //
    gmlCaxBodyHld Copy();

    ///
    // Gets the cax body.
    //
    caxBODY& GetCaxBody()
    {
        return m_zBodyHld.GetPtr()->GetCaxBody();

    } // GetCaxBody

    ///
    // Gets the cax body.
    //
    const caxBODY& GetCaxBody() const
    {
        return m_zBodyHld.ConstGet().GetCaxBody();

    } // GetCaxBody

    ///
    // Gets the acis body pointer.
    //
    void* GetBodyPtr()
    {
        return m_zBodyHld.GetPtr()->GetBodyPtr();

    } // GetBodyPtr

    ///
    // Gets the acis body pointer.
    //
    const void* GetBodyPtr() const
    {
        return m_zBodyHld.ConstGet().GetBodyPtr();

    } // GetBodyPtr

    ///
    // Checks if the instance has a valid body.
    //
    bool HasValidBody() const
    {
        return (m_zBodyHld.HasValue() &&
            m_zBodyHld.ConstGet().HasValidBody());

    } // HasValidBody

    ///
    // Gets the body id. If there is no valid body, returns -1.
    //
    int GetBodyId() const
    {
        if (HasValidBody())
        {
            return m_zBodyHld.ConstGet().GetBodyId();
        }

        return -1;

    } // GetBodyId

    ///
    // Gets the marking id. If there is no valid body, returns -1.
    //
    int GetMarkId() const
    {
        if (HasValidBody())
        {
            return m_zBodyHld.ConstGet().GetMarkId();
        }

        return -1;

    } // GetMarkId

    ///
    // Gets the transform.
    //
    const gslMatrix& GetTransform() const
    {
        return m_zXForm;

    } // GetTransform

    ///
    // Marks the body with body identifier.
    //
    void MarkBody();

    ///
    // Unmarks the body. Removes all the bool marks created by MarkBody call.
    //
    void UnmarkBody();

    ///
    // Sets persistent id generic attribute to the body. Deletes any previously
    // attached generic attributes from the body.
    //
    void SetPersIdGenAttribute();

public:
    //---------------------------------------------------------------------
    // Operator methods.
    //---------------------------------------------------------------------

    ///
    // Assignment operator.
    //
    // body - in - gmlBodyInstance to be copied.
    //
    gmlBodyInstance& operator=(const gmlBodyInstance& bodyInst);

private:
    ///
    // Holder to the wrapper class for cax body.
    //
    gmlCaxBodyHld  m_zBodyHld;

    ///
    // Transform to be used on the body before boolean operation.
    //
    gslMatrix m_zXForm;

}; // Class gmlBodyInstance

//
// Create 1D Array list of gmlBodyInst holder.
//
COWLIST_DECL(gmlBodyInstance, gmlBodyInstList);

#endif // #ifndef gmlBody