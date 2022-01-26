tree = {
    textureType = "multi",
    rows = 3,
    maxColumns = 4,
    positionDiffY = 4,

    objectType = "plant",
    growMinTime = 10,
    growMaxTime = 20,
    rotationSpeed = 2,
    rotationPower = 1.2,
    rotationRandomize = true,

    buildBlock = true,
    movingBlock = true,

    useShadow = true,
    shadowX = -8,
    shadowY = -10,
    shadowScale = 1.2,

    seasonVariants = {
        WINTER = {
            customTextureName = "tree_winter";
            colorBase = {255, 255, 255},
            colorVariation = {0, 0, 0},
        },

        ANY = {
            colorVariation = {50, 50, 50},
        },
    },
}