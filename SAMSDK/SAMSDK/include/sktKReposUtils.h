/* -*- mode: c++ -*- */
#ifndef sktKUtils_h
#define sktKUtils_h

// Begin Local Includes
#include <gmlSketchRepository.h>

// Forward decls
class skeSketch;
class basMdb;

//
// Helper functions for fetching the Sketch Repository from the basis.
//
gmlSketchRepository& sktKGetSketchRepos(
	basMdb& mdb,
	const QString& modelName
);

const gmlSketchRepository& sktKConstGetSketchRepos(
	const basMdb&,
	const QString& modelName
);

const gmlSketchRepository& sktKConstGetSketchRepos(const QString& model);

//
// Helper functions to fetch the "current" Sketch, that is the sketch that
// is associated with the current viewport.
//
skeSketch* sktKGetCurrentSketch();
const skeSketch* sktKGetCurrentConstSketch();
skeSketch* sktKGetNamedSketch(const QString& name);
const skeSketch* sktKGetNamedConstSketch(const QString& name);

#endif