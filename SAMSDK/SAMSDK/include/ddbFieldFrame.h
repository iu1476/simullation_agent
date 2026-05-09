#ifndef ddbFieldFrame_h
#define ddbFieldFrame_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbFieldFrame.h
//
// Description:
//
// Includes

// Begin local includes

#include <ddbFieldDescription.h>
#include <ddbScalarDouble.h>
#include <ddbScalarFloat.h>
#include <ddbScalarBool.h>
#include <ddbScalarInt.h>
#include <ddbField.h>
#include <ddbVectorFloat.h>
#include <ddbVectorDouble.h>
#include <ddbMatrixFloat.h>
#include <ddbMatrixDouble.h>
#include <ddbTensorFloat.h>
#include <ddbTensorDouble.h>
#include <ddbQuaternionFloat.h>
#include <ddbQuaternionDouble.h>
#include <ddbEnumeration.h>
#include <ddbPartInstance.h>
#include <ddbElementClass.h>
#include <ddbFieldContainer.h>

#include <resFieldFrameShortcut.h>
#include <resTypes.h>

#include <cowListInt.h>
#include <cowCOW.h>

// Class definition

class ddbFieldFrame
{
public:
     ddbFieldFrame(const resFieldFrameShortcut& sc);

     void allocateField(const ddbFieldDescription&, resFieldDataFloat&);
     void allocateField(
	  const ddbFieldDescription&, resFieldDataFloat&, resFieldDataFloat&);
     void allocateField(const ddbFieldDescription&, resFieldDataDouble&);
     void allocateField(
	  const ddbFieldDescription&, resFieldDataDouble&,
	  resFieldDataDouble&);
     void allocateField(const ddbFieldDescription&, resFieldDataInt&);
     void allocateField(const ddbFieldDescription&, resFieldDataEnm&);
     void allocateField(const ddbFieldDescription&, resFieldDataBool&);
     ddbField Field(const ddbFieldDescription&, resFieldDataFloat&);
     ddbField Field(const ddbFieldDescription&, resFieldDataFloat&, 
                     int rows, int cols,         // matrix dimensions and type
                     resMatrixTypeEnm type=res_MATRIX_GENERIC);
     ddbField Field(const ddbFieldDescription&, resFieldDataFloat&, 
                     resFieldDataFloat&);
     ddbField Field(const ddbFieldDescription&, resFieldDataDouble&);
     ddbField Field(const ddbFieldDescription&, resFieldDataDouble&, 
                     int rows, int cols,         // matrix dimensions and type
                     resMatrixTypeEnm type=res_MATRIX_GENERIC);
     ddbField Field(const ddbFieldDescription&, resFieldDataDouble&,
		     resFieldDataDouble&);
     ddbField Field(const ddbFieldDescription&, resFieldDataInt&);
     ddbField Field(const ddbFieldDescription&, resFieldDataBool&);
     ddbField Field(const ddbFieldDescription&, resFieldDataEnm&);

     ddbTensorFloat ConstTensorField(const QString&, resOutputPositionEnm, 
				      const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbVectorFloat ConstVectorField(const QString&, resOutputPositionEnm, 
				      const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbScalarFloat ConstScalarField(const QString&, resOutputPositionEnm, 
				      const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbQuaternionFloat ConstQuaternionField(const QString&, resOutputPositionEnm, 
					      const ddbPartInstance&, int, const ddbElementClass&) const;
    
     ddbTensorDouble ConstTensorDoubleField(const QString&, resOutputPositionEnm, 
					     const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbVectorDouble ConstVectorDoubleField(const QString&, resOutputPositionEnm, 
					     const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbScalarDouble ConstScalarDoubleField(const QString&, resOutputPositionEnm, 
					     const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbQuaternionDouble ConstQuaternionDoubleField(const QString&, resOutputPositionEnm, 
						     const ddbPartInstance&, int, const ddbElementClass&) const;

     ddbScalarInt ConstScalarIntField(const QString&, resOutputPositionEnm, 
				       const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbScalarInt ConstScalarBooleanField(const QString&, resOutputPositionEnm, 
					   const ddbPartInstance&, int, const ddbElementClass&) const;
     ddbEnumeration ConstEnumerationField(const QString&, resOutputPositionEnm, 
					   const ddbPartInstance&, int, const ddbElementClass&) const;

     ddbTensorFloat ConstTensorField(const QString&, resOutputPositionEnm, 
				      const ddbPartInstance&, int, const ddbElementClass&, 
				      const cowListInt&) const;
     ddbVectorFloat ConstVectorField(const QString&, resOutputPositionEnm, 
				      const ddbPartInstance&, int, const ddbElementClass&, 
				      const cowListInt&) const;
     ddbScalarFloat ConstScalarField(const QString&, resOutputPositionEnm, 
				      const ddbPartInstance&, int, const ddbElementClass&, 
				      const cowListInt&) const;
     ddbQuaternionFloat ConstQuaternionField(const QString&, resOutputPositionEnm, 
					      const ddbPartInstance&, int, const ddbElementClass&, 
					      const cowListInt&) const;

     ddbTensorDouble ConstTensorDoubleField(const QString&, resOutputPositionEnm, 
					     const ddbPartInstance&, int, const ddbElementClass&,
					     const cowListInt&) const;
     ddbVectorDouble ConstVectorDoubleField(const QString&, resOutputPositionEnm, 
					     const ddbPartInstance&, int, const ddbElementClass&, 
					     const cowListInt&) const;
     ddbScalarDouble ConstScalarDoubleField(const QString&, resOutputPositionEnm, 
					     const ddbPartInstance&, int, const ddbElementClass&, 
					     const cowListInt&) const;
     ddbQuaternionDouble ConstQuaternionDoubleField(const QString&, resOutputPositionEnm, 
						     const ddbPartInstance&, int, const ddbElementClass&, 
						     const cowListInt&) const;

     ddbScalarInt ConstScalarIntField(const QString&, resOutputPositionEnm, 
				       const ddbPartInstance&, int, const ddbElementClass&, 
				       const cowListInt&) const;
     ddbScalarBool ConstScalarBooleanField(const QString&, resOutputPositionEnm, 
					    const ddbPartInstance&, int, const ddbElementClass&, 
					    const cowListInt&) const;
     ddbEnumeration ConstEnumerationField(const QString&, resOutputPositionEnm, 
					   const ddbPartInstance&, int, const ddbElementClass&, 
					   const cowListInt&) const;

//    ddbField field(const QString&) const;
     ddbTensorFloat tensorField(int) const;
     ddbVectorFloat vectorField(int) const;
     ddbMatrixFloat matrixField(int) const;
     ddbScalarFloat scalarField(int) const;
     ddbQuaternionFloat quaternionField(int) const;
     ddbTensorDouble tensorDoubleField(int) const;
     ddbVectorDouble vectorDoubleField(int) const;
     ddbMatrixDouble matrixDoubleField(int) const;
     ddbScalarDouble scalarDoubleField(int) const;
     ddbQuaternionDouble quaternionDoubleField(int) const;
     ddbScalarInt integerField(int) const;
     ddbScalarBool booleanField(int) const;
     ddbEnumeration enumerationField(int) const;

     int numField() const;
     ddbFieldContainer field() const;
     
     const resFieldFrame& fieldFrame() const;
     resFieldFrameShortcut Shortcut() const { return shortcut; }

private:
     resFieldFrameShortcut shortcut;

};

#include <cowCOW.T>
COWCOW_DECL(ddbFieldFrame);

#endif 
