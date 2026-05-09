/* -*- mode: c++ -*- */
#ifndef skcKReposUtils_h
#define skcKReposUtils_h

// Begin Local Includes
#include <gmlSketchRepository.h>
#include <cowListString.h>

// Forward decls
class skcSketch;
class basMdb;

//
// Helper functions for fetching the Sketch Repository from the basis.
//
gmlSketchRepository& skcKGetSketchRepos(basMdb&, const QString& modelName);

const gmlSketchRepository& skcKConstGetSketchRepos(const basMdb&, const QString& modelName);

const gmlSketchRepository & skcKConstGetSketchRepos(const QString &model);

skcSketch& skcKGetSketch(basMdb& mdb, const QString& modelName, int sketchId);

//
// Helper functions to fetch the "current" Sketch, that is the sketch that
// is associated with the current viewport.
//
// pointer because it can be null.
skcSketch* skcKGetCurrentSketch();

// pointer because it can be null.
const skcSketch* skcKGetCurrentConstSketch();

skcSketch* skcKGetNamedSketch(const QString& name);
const skcSketch* skcKGetNamedConstSketch(const QString& name);

const skcSketch* skcKGetConstSketchFromId(const QString & modelName, int sketchId);
skcSketch* skcKGetSketchFromId(const QString & modelName, int sketchId);

cowListString skcKGetSketchNames();

#endif
