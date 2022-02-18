treeBig = {
    textureType = "multi",
    rows = 1,
    maxColumns = 4,
    positionDiffY = 4,
	tileWidth = 2,
    tileHeight = 2,

    objectType = "plant",
    growMinTime = 10,
    growMaxTime = 20,
    rotationSpeed = 2,
    rotationPower = 1.3,
    rotationRandomize = true,

    buildBlock = true,
    movingBlock = true,

    seasonVariants = {
		AUTUMN = {
            customTextureName = "treeBig_autumn";
            colorBase = {170, 70, 10},
            colorVariation = {50, 20, 2},
        },
        WINTER = {
            customTextureName = "treeBig_winter";
        },

        ANY = {
            colorVariation = {50, 50, 50},
        },
    },
}