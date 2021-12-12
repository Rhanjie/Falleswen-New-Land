woodcutter = {
    textureType = "animation",
    rows = 4,
    maxColumns = 10,
    animations = {
        idle = {0, 8, 0.8},
        walk = {1, 10, 0.1},
        walkWithStuff = {2, 10, 0.1},
        gather = {3, 7, 0.1, "wood"}
    },

    targetable = false,
    health = 10,
    speed = 20,

    useShadow = true,
    shadowScale = 0.5,
    shadowX = -3,
    shadowY = -1
}