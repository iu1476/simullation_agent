/* -*- mode: c++ -*- */
#ifndef skcParameter_h
#define skcParameter_h

//
// Includes
//

// Begin local includes

#include <typTypeTag.h>
#include <clsxpListString.h>
#include <clsUid.h>
#include <skcTypes.h>
#include <clsIntCOW.h>


// End local includes

class skcSketch;
typedef void vnode;
typedef void enode;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;
class skcDim;

class skcParameter
{
public:

    // so only Sketch can assign id
    friend class skcSketch;
    
    // Constructors, Destructor
    skcParameter(const QString& name,
		  const QString& dimPath,
		  const QString& expression,
		  skcSketch& sketch);
    skcParameter(const skcParameter&);
    virtual ~skcParameter();
    
    // Operators
    skcParameter& operator=(const skcParameter&);
    bool operator==(const skcParameter&) const;
    bool operator!=(const skcParameter&) const;
    
    skcParameter* Copy()const;

    // Member functions

    // Get/Set methods first
    enode* GetDCMEquationNode() const;
    void SetDcmEquationNode(enode* node);

    vnode* GetDcmNode()const;
    void SetDcmNode(vnode* node);
    
    // draw type
    void SetValue(double value);
    double GetValue() const;

    const QString& GetPath()const{return _associatedDim;}
    void SetPath(const QString& path){ _associatedDim=path;}

    int GetID()const{return _paramId;}
    void SetID(int id){_paramId =id;}

    const cowListString& GetVarNames()const{return _varNames;}
    cowListString& GetVarNames(){return _varNames;}

    QString GetName()const;
    void SetName(const QString& name);

    QString GetExpression()const;
    void SetExpression(const QString& expression);

    skcStatus GetStatus()const{return _status;}
    void SetStatus(skcStatus stat){_status = stat;}
    
    void RecreateOriginalExpression(const cowListString& varNames,const cowListString& allParameterNames);
    void ModifyExpressionForDeletedParameter(const QString& deletedParamName);
    bool IfAlreadyProcessedParamUsed()const;
    bool IsNameValid(QString& errorString)const;
    bool IsParameterValid(QString& errorString)const;
    bool IsExpressionValid(QString& errorString)const;
    skcDim* GetDimension()const{return _dimension;}
    void RecoverPointersFromIds(skcSketch& sketch);
    bool RecreateDcmData(skcSketch& sketch);
    bool GetEquationResidualValue(double& resValue)const;
    double GetDCMValue()const;//used for passing a start value to DCM
    void UpdateValue();//to change the expression if value of dimension is changed.
    static int GetDimensionFromPath(const QString&, const skcSketch*);
    bool IsLinearEquation();
    bool EvaluateExpression(double&)const;
    // for database streaming
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

     //new database functions
    void DBWrite(const clsWriteVisitor& wv ) const;
    static void InitializeMetadata(clsClassRegistrar& reg );
    skcParameter(const clsReadVisitor& rv );//new constructor for database
    static void CowDtor( clsIntCOW* cow );
private:
    clsUid m_ClsUid;
private:
    void PopulateReservedKeywords();
    bool AreAllVariablesPositive()const;
    void SetInternalExpression();    
    void ParseExpression();
    void AddVariablesToEquation();
    void UpdateEquation();    
    
    enode*        _enode; // 16, 2 ///as one variable has at the most only one equation.
    vnode*        _vnode; // 24, 3
    QString     _name; // 32, 4; 40, 5
    QString     _associatedDim; // 48, 6; 56, 7
    QString     _expression; // 64, 8; 72, 9
    skcSketch*     _sketch; // 80, 10
    int           _dimId;
    skcDim*     _dimension;
    clsxpListString  _varNames;
    QString _originalExpression;
    int           _paramId;

    skcStatus _status;
    cowListString _reservedKeywords;
    cowListString _delimiters;
};

#endif  // #ifdef skcParameter_h