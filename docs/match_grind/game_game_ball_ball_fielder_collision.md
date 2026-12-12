# game/game/ball/ball_fielder_collision  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- checkFielderCollisionPotential: the copy inlined into processBallFielderCollision uses the target's or./beq/li idiom. The standalone function needs the full 0/1 normalize, and the log marks this as an inliner-context difference. No single source form matched both.
- The log's rodata-label rows (anonymous @N vs lbl_3_rodata_XXXX) predate the report, which now shows .rodata 100%. Recheck before acting on them.
