# main/main/model/bone_callbacks  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- Flip to Matching pending (configure.py edit not made by the match run): `-cpp_exceptions on` is already on the Object; extab, extabindex, .text and .sdata are 100%.
- Flip-axis arguments (`1`, `4`, `paratroopaFlipAxes`) are bit sets (bit 0 = X, bit 1 = Y, bit 2 = Z, from fn_80063028/fn_800633AC in model/bone_matrix.c); no enum or macro exists for them in a shared header.
- Bone IDs in the callbacks (`'@'`, `'A'`, `'G'`, `'J'`, `'K'`) are written as characters like magikoopaMirrorBoneCallback; no bone-ID enum exists.
