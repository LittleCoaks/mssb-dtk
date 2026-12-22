# menus/menus/system/model_state_reset  (.text 100.00%, 1/1 functions matched)
Status: complete

## Open questions
- `hugeAnimStruct._000C[21]` and `_00BC[21]` have no named count, so their loops use the literal 21.
- settingValuesTo0 zeroes the animation bookkeeping block (hugeAnimStruct), not settings. The name may be wrong, but there is no evidence for a better one.
