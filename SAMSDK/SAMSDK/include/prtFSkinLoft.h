/* -*- mode: c++ -*- */
#ifndef prtFSkinLoft_h
#define prtFSkinLoft_h

// Begin local includes
#include <prtFFeature.h>
/* todo
#include <geuEdgeDescriptor.h>
*/
#include <gmlInstanceGC.h>
#include <clsUid.h>


// End local includes
class aioostream;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


/*
 * This class defines the new loft feature
 *
 */



enum prtFTangencyEnm
{
	prtF_TangentNone = 0,
	prtF_TangentNormal,
	prtF_TangentRadial,
	prtF_TangentSpecified
};

typedef omuPrimEnum<prtFTangencyEnm, 1> prtFTangencyConst;

/*todo
class prtFSkinLoft : public prtFFeature
{
public:

	prtFSkinLoft(const prtFSkinLoft& obj);

	/// base constructor
	prtFSkinLoft(int pnum,
		ftrFeatureType type,  ///<Type cut/shell/ or solid
		int numSections,
		ftrFeatureList*,
		const gmlListInstanceGC*,
		bool keepBoundaries = false
	);

	virtual ~prtFSkinLoft();

	virtual ftrFeature* Copy() const;

	// Operators 

	prtFSkinLoft& operator=(const prtFSkinLoft&);
	bool operator==(const prtFSkinLoft&) const;
	bool operator!=(const prtFSkinLoft&) const;

	// Member functions

	bool Regenerate(ftrFeatureList*);

	void SetPaths(int num_paths,
		const gmlListInstanceGC*&,
		bool virtual_guides);
	void SetEndCondition(prtFTangencyEnm startcond,
		double startangle,
		double startmag,
		prtFTangencyEnm endcond,
		double endangle,
		double endmag);


	bool OK() const;                         // is feature sanity OK?

	void Print(aioostream&) const;                // print details
	void SpecInfo(aioostream&) const;             // Info

	// Messaging/database interface


	virtual typTypeTag     DynTypeId() const;

	static typTypeTag      TypeId();


	prtFSkinLoft* DeepCopy() const
	{
		return (prtFSkinLoft*)(this->ftrFeature::DeepCopy());
	}


	// Variables.  MUST be declared const since they're public

protected:

private:

	bool                 _ok;

	int                _nmr_sections;
	geuArrayEdgeDescriptor* _secs_descriptors;
	void _clearDescriptors();           //utility function
	bool GetKeepIntBoundariesParamVal();

	bool _has_path;
	bool _virtual_guides;
	int _nmr_paths;
	geuArrayEdgeDescriptor* _paths_descriptors;
	bool _angle_defined;
	prtFTangencyEnm _startcond, _endcond;
	double _start_angle, _end_angle;
	double _start_mag, _end_mag;

public:

	// Messaging/Database interface
	prtFSkinLoft(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:

	clsUid m_ClsUid;
	clsUid m_SectionDescriptorsClsUid;
	clsUid m_PathDescriptorsClsUid;
};
*/

#endif  // #ifdef prtFSkinLoft_h