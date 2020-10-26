woodcutter = {
    textureType = "animation",
    rows = 4,
    maxColumns = 6,
    animations = {
        idle = {0, 6, 0.8},
        walk = {1, 6, 0.2},
        walkWithStuff = {2, 6, 0.15},
        gather = {3, 4, 0.2, "wood"}
    },

    targetable = false,
    health = 10,
    speed = 15,

    useShadow = true,
    shadowScale = 0.5,
    shadowX = -3,
    shadowY = -1
}