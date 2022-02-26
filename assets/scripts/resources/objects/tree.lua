tree = {
    textureType = "multi",
    rows = 1,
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

    seasonVariants = {
		AUTUMN = {
            customTextureName = "tree_autumn";
            colorVariation = {20, 20, 20},
        },
        WINTER = {
            customTextureName = "tree_winter";
        },

        ANY = {
            colorVariation = {50, 50, 50},
        },
    },
}