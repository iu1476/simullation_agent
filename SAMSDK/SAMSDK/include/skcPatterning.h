/* -*- mode: c++ -*- */
#ifndef skcPatterning_h
#define skcPatterning_h

//Begin local includes
#include <omiBlkBitVect.h>
class skcSketch;
class gslPoint;

class skcPatterning
{
public:
	skcPatterning(skcSketch* sketch);
	~skcPatterning();

	void CreateLinearPattern(const omiBlkBitVect& geomIds,
		int nmrI_dir1,
		double spc_dir1,
		double angle_dir1,
		bool flip_dir1,
		int nmrI_dir2,
		double spc_dir2,
		double angle_dir2,
		bool flip_dir2,
		const omiBlkBitVect& vertIds = omiBlkBitVect(),
		bool doPreview = false);

	void CreateRadialPattern(const omiBlkBitVect& geomIds,
		int nmr_inst,
		double tot_ang,
		const gslPoint& center,
		const omiBlkBitVect& vertIds = omiBlkBitVect(),
		bool doPreview = false);

private:
	skcSketch* _sketch;
};

#endif