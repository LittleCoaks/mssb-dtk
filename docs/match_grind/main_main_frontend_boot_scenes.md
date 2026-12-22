# main/main/frontend/boot_scenes  (.text 100.00%, 14/14 functions matched)
Status: complete

## Open questions
- Enum-shaped values with no enum in the repo, left as literals: the state machine in item+0x34, scene ids in changeScene(1/3, ...), loadUIContainer id 0x16, boot-sequence step numbers, and the descriptor tag 0x16 (texture container id).
- DrawingSceneStruct fields +0x14 to +0x3C have no names. fn_80069B68, bootScenes_removeWhenResultRead, bootScenes_updateTitleScreen and fn_8006C088 use raw item offsets.
- symbols.txt sizes: BootSequenceFiles should be 0x10 with a 0x10 object at 0x801092D8; demoOverlayUIRecords should be 0x40 with a 0xC object at 0x801093B8. Until those change, objdiff shows the two .data rows at 66.67% and 86.86%.
