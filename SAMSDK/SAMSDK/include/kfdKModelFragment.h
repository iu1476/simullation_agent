#ifndef kfdKModelFragment_h
#define kfdKModelFragment_h

// Begin local includes
#include <kfdCAnalyticalFieldCont.h>
#include <basModelFragment.h>

// Forward declarations
class kfdKModelFragment : public basModelFragment
{
public:
    kfdKModelFragment();
    ~kfdKModelFragment();
    kfdKModelFragment( const kfdKModelFragment&);

    omuPrimitive* ExpressionField(omuArguments& args);
	omuPrimitive* MappedField(omuArguments& args);
    omuPrimitive* DiscreteField(omuArguments& args);
    omuPrimitive* GetAnalyticalFields();
    omuPrimitive* GetDiscreteFields();
    omuPrimitive* GetAllFields();

    omuPrimitive* Copy() const;

    omuPrimitive* CopyAnalyticalField( omuArguments& args );
    omuPrimitive* CopyDiscreteField( omuArguments& args );
    virtual QString CommandPath( const QString&, const QString&, omuArguments&) const;
};

#endif
