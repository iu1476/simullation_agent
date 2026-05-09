/*   -*- mode: c++ -*-   */
#ifndef aifInteractionOpStatus_h
#define aifInteractionOpStatus_h

// Includes

// Begin local includes
#include <aifOpStatus.h>
/*
to do
#include <kinCInteractionContainer.h>
*/
// Forward declarations

// Class definition

class aifInteractionOpStatus: public aifOpStatus
{
  public:

    aifInteractionOpStatus();
	/* to do
    void Configure(const kinCInteractionContainer& ints,
                   const cowListString& stepKeys);
	
    bool OpNew( const kinCInteraction &itn, const QString& stepName) const;
	*/
  private:
	/*
	to do  
    void PopulateMembers(const kinCInteractionContainer&);
	*/
    virtual int Key(typTypeTag t, const bool &usesField) const;

};

#endif /* aifInteractionOpStatus_h */
