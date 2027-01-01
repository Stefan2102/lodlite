#pragma once
// Snow and ash on object LOD. Full models get them at run time: a STAT's directional material
// (DNAM -> MATO) is projected onto its upward faces. The engine does the same for object LOD,
// by shape name (SkyrimSE.exe, the BTO loader): shapes named objsnow / objash (and -LargeRef) get
// the default objects SnowLODMaterial / AshLODMaterial (ash falls back to snow when a game has no
// ash), faces up to fLODSnowThresholdAngle:Terrain. Shipped HD mountain snow LODs (*_lod_0h /
// *_lod_0l) set SLSF1_Vertex_Alpha and encode their LODOBJECTSHD snow bias in vertex alpha
// (0.50 heavy, ~0.40 light); those go into objsnowHD (flags2 0x80000021, SnowLODMaterialHD,
// fHDLODSnowThresholdAngle) with their vertex alpha preserved, matching vanilla and DynDOLOD.
// There is no alpha-tested (passthru) snow shape.
//
// Which materials are snow or ash: the engine's LOD only has those two, and a MATO record has no
// type field, so its editor ID says it (SnowMaterialMountain1P, AshMaterialSolstheimMtns1P; moss,
// ice and sulfur materials stay bare). A material whose model has no shapes is switched off
// (Better Dynamic Snow gives glaciers bds_blankmaterial.nif). This matches DynDOLOD's choice on
// every snow and ash ref of this modlist.
#include "ObjectChunk.h"
#include "Seasons.h"

#include <unordered_map>

namespace lodlite::lod {

enum class Cover : uint8_t { None, Snow, Ash };

class CoverIndex {
public:
	// Classifies every MATO of the model once (reads the model of each snow or ash material).
	CoverIndex(const world::WorldModel& model, MeshCache& meshes);
	Cover of(const world::BaseObject& base) const;
	Cover of(const world::BaseObject& base, uint32_t refId, uint32_t baseId, const WinterSnowContext* winterSnow) const;
	size_t count(Cover c) const;

private:
	std::unordered_map<uint32_t, Cover> byMaterial_;
};

// Shape name stem for object LOD: obj, objsnow, objsnowHD, objash (the writer appends -LargeRef).
const char* coverShapeName(Cover c, bool hd = false);

}
