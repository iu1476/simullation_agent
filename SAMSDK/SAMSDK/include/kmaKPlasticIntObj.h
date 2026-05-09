#ifndef kmaKPlasticIntObj_h
#define kmaKPlasticIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKPlasticIntObj
//

// Begin local includes
#include <kmaCPlastic.h>
#include <kmaKMaterialOptionIntObj.h>
#include <kmaCTypeTable.h>
#include <basShortcut.h>

// Shortcut declarations
/*basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 98933, kmaKRateDependentInPlasticShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 139940, kmaKPotentialInPlasticShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 140262, kmaKCyclicHardeningInPlasticShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 87727, kmaKOrnlInPlasticShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 92393, kmaKCycledPlasticInPlasticShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 112399, kmaKAnnealTemperatureInPlasticShortcut);
*/

class kmaKPlasticIntObj : public kmaKMaterialOptionIntObj
{
public:
	kmaKPlasticIntObj(const kmaKMaterialOptionShortcut& shortcut);
	kmaKPlasticIntObj();
	kmaKPlasticIntObj(const kmaKPlasticIntObj& copy);
	kmaKPlasticIntObj(omuArguments&);
	virtual ~kmaKPlasticIntObj();
	virtual omuPrimitive* Copy() const;

	// Method functions

	omuPrimitive* RateDependent(omuArguments&);
	omuPrimitive* Potential(omuArguments&);
	omuPrimitive* CyclicHardening(omuArguments&);
	omuPrimitive* Ornl(omuArguments&);
	omuPrimitive* CycledPlastic(omuArguments&);
	omuPrimitive* AnnealTemperature(omuArguments&);
	omuPrimitive* SetValues(omuArguments&);

	// Member functions
	omuPrimitive* GetHardening() const;
	omuPrimitive* GetRate() const;
	omuPrimitive* GetDataType() const;
	omuPrimitive* GetStrainRangeDependency() const;
	omuPrimitive* GetNumBackstresses() const;
	omuPrimitive* GetTemperatureDependency() const;
	omuPrimitive* GetDependencies() const;
	omuPrimitive* GetTable() const;
	omuPrimitive* GetRateDependent() const;
	omuPrimitive* GetPotential() const;
	omuPrimitive* GetCyclicHardening() const;
	omuPrimitive* GetOrnl() const;
	omuPrimitive* GetCycledPlastic() const;
	omuPrimitive* GetAnnealTemperature() const;

	void DeleteMember(const QString&) const;
	static const char* TypeName();
	const kmaCPlastic* GetPointer() const { return (kmaCPlastic*)pointer; }
	void SetPointer(kmaCPlastic* ptr) { pointer = ptr; }
	virtual QString FullRepr() const;
	virtual omuPrimWrapper* ConstGetWrapper() const;

	static kmaCPlastic* ConstructObject(omuArguments& args);


private:
	static omuInterfaceObj::methodTable methods[8];
	static omuInterfaceObj::memberTable members[15];
};

#endif // kmaK_PlasticIntObj_h