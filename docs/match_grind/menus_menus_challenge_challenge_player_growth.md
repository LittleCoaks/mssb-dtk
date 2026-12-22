# menus/menus/challenge/challenge_player_growth  (.text 100.00%, 5/5 functions matched)
Status: complete

## Open questions
- The record screen reads a signed byte at 0x197843. Name this field when its writer is known.
- challenge_playerGrowthTask traverses CHALLENGE_SHOP_ITEM_COUNT with an empty body before the item scan. The first loop has no observable work. Its original purpose is unknown.
