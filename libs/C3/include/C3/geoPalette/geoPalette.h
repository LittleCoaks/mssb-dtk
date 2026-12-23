#ifndef _C3_GEOPALETTE_GEOPALETTE_H_
#define _C3_GEOPALETTE_GEOPALETTE_H_

#include "C3/actor.h"
#include "mssbTypes.h"
#include "C3/geoPalette.h"

void* LoadGeoPalette(DODisplayDataPtr pal);

void convertGeometryAndSknHeader(void* geo, void* skn);

void AdjustGEOPalettePointers(DODisplayDataPtr pal);

void* AdjustGPLDataPointers(DODisplayLayout* layout, struct DODisplayObj* dispObj);

typedef void (*DOShadowStageCallback)(void*, void*, void*, void*, void*, void*);

void UpdateTexturePalettePointers(DODisplayDataPtr pal, void* tex);
void DOSetShadowStageCallback(DOShadowStageCallback cb);

void GEOFreePaletteTextures(DODisplayDataPtr pal);

#endif // _C3_GEOPALETTE_GEOPALETTE_H_
