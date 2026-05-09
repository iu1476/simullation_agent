/*   -*- mode: c++ -*-   */
#ifndef aifElset_h
#define aifElset_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifElset.h
//
// Description:  Converter for *Elset
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <akwModelInfo.h>
#include <aifSet.h>
#include <cowListInt.h>
#include <cowMapInt2ListInt.h>

// Forward declarations

class asoFPartInstance;
class asoKAssembly;
class rgnKRegion;
class rgnFSet;

// Class definition

class aifElset: public akwKeyword
{
  public:

    // Assembly Set
    aifElset(const akwModelInfo& modelInfo,
	      const rgnFSet&,
	      const asoKAssembly&,
	      const QString& setName);

    // Part Sets
    aifElset(const akwModelInfo& modelInfo,
	      const rgnFSet&,
	      const asoKAssembly& assy,
	      const asoFPartInstance& inst,
	      const QString& setName);

    // Element set for the entire part
    aifElset(const akwModelInfo& modelInfo,
	      const asoFPartInstance& pi,
	      const asoKAssembly& assy,
	      const QString& setName,
              bool isAssyScope);

    // Simple constructor
    aifElset(const akwModelInfo& modelInfo,
              const QString& setName,
              const cowMapInt2ListInt& elements,
              bool isAssyScope);

    // Set from Sets
    aifElset( const akwModelInfo &mi, const QString &setName,
               const cowListString &members, bool isAssyScope=true);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

    virtual bool IsEmpty()const;

  private:

    void GenerateSet(const rgnKRegion&, int instId);
    void CheckSetUniqueness() const;

    QString elsetName; // 8, 1; 16, 1
    cowMapInt2ListInt elsetMap; // 24
    cowListString setFromSets; // 48
    cowListInt featureIds; // Used to track connector wire features, 80
    const akwModelInfo& modelInfo; // 
    bool isAssyScope;
    bool isAssySet;


};

#endif /* aifElset_h */
