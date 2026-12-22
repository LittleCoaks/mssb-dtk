#include "main/graphics/texture_header.h"
#include "main/ui/ui_records.h"

void convertTextureHeader(void* tex) {
    TextureRecord* entry;
    int i;

    entry = tex;
    i = 0;
    while (i < ((TextureHeader*)tex)->count) {
        if (entry->pixels != NULL) {
            entry->pixels = (void*)((u32)tex + (u32)entry->pixels);
        }
        if (entry->tlut != NULL) {
            entry->tlut = (void*)((u32)tex + (u32)entry->tlut);
        }
        entry++;
        entry->index = i;
        i++;
    }
}
